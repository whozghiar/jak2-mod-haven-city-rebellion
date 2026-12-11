#include "Tools.h"

#include "common/goos/ParseHelpers.h"
#include "common/util/DgoWriter.h"
#include "common/util/FileUtil.h"

#include "goalc/build_actor/jak1/build_actor.h"
#include "goalc/build_level/jak1/build_level.h"
#include "goalc/build_level/jak2/build_level.h"
#include "goalc/build_level/jak3/build_level.h"
#include "goalc/build_sbk/build_sbk.h"
#include "goalc/compiler/Compiler.h"
#include "goalc/data_compiler/dir_tpages.h"
#include "goalc/data_compiler/game_count.h"
#include "goalc/data_compiler/game_text_common.h"

#include <cctype>
#include <map>

#include "fmt/format.h"

CompilerTool::CompilerTool(Compiler* compiler) : Tool("goalc"), m_compiler(compiler) {}

bool CompilerTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }

  if (!m_compiler->knows_object_file(fs::path(task.input.at(0)).stem().string())) {
    return true;
  }
  return Tool::needs_run(task, path_map);
}

bool CompilerTool::run(const ToolInput& task, const PathMap& /*path_map*/) {
  // todo check inputs
  try {
    CompilationOptions options;
    options.filename = task.input.at(0);
    options.color = true;
    options.write = true;
    m_compiler->asm_file(options);
  } catch (std::exception& e) {
    lg::print("Compilation failed: {}\n", e.what());
    return false;
  }
  return true;
}

namespace {
DgoDescription parse_desc_file(const std::string& filename, goos::Reader& reader) {
  auto& dgo_desc = reader.read_from_file({filename}).as_pair()->cdr;
  if (goos::list_length(dgo_desc) != 1) {
    throw std::runtime_error("Invalid DGO description - got too many lists");
  }
  auto& dgo = dgo_desc.as_pair()->car;

  DgoDescription desc;
  auto& first = dgo.as_pair()->car;
  desc.dgo_name = first.as_string()->data;
  auto& dgo_rest = dgo.as_pair()->cdr.as_pair()->car;

  for_each_in_list(dgo_rest, [&](const goos::Object& entry) {
    if (!entry.is_string()) {
      throw std::runtime_error(fmt::format("Invalid file name for DGO: {}\n", entry.print()));
    }

    DgoDescription::DgoEntry o;
    const auto& file_name = entry.as_string()->data;
    // automatically deduce dgo name
    // (not really a fan of how this is written...)
    if (file_name.length() > 2 && file_name.substr(file_name.length() - 2, 2) == ".o") {
      // ends with .o so it's a code file
      o.name_in_dgo = file_name.substr(0, file_name.length() - 2);
    } else if (file_name.length() > 6 && file_name.substr(file_name.length() - 6, 6) == "-ag.go") {
      // ends with -ag.go so it's an art group file
      o.name_in_dgo = file_name.substr(0, file_name.length() - 6);
    } else if (file_name.length() > 3 && file_name.substr(file_name.length() - 3, 3) == ".go") {
      // ends with .go so it's a generic data file
      o.name_in_dgo = file_name.substr(0, file_name.length() - 3);
    }
    o.file_name = file_name;
    desc.entries.push_back(o);
  });
  return desc;
}
}  // namespace

DgoTool::DgoTool() : Tool("dgo") {}

bool DgoTool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto desc = parse_desc_file(task.input.at(0), m_reader);
  build_dgo(desc, path_map.output_prefix);
  return true;
}

std::vector<std::string> DgoTool::get_additional_dependencies(const ToolInput& task,
                                                              const PathMap& path_map) {
  std::vector<std::string> result;
  auto desc = parse_desc_file(task.input.at(0), m_reader);
  for (auto& x : desc.entries) {
    // todo out
    result.push_back(fmt::format("out/{}obj/{}", path_map.output_prefix, x.file_name));
  }
  return result;
}

TpageDirTool::TpageDirTool() : Tool("tpage-dir") {}

bool TpageDirTool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  compile_dir_tpages(task.input.at(0), path_map.output_prefix);
  return true;
}

CopyTool::CopyTool() : Tool("copy") {}

bool CopyTool::run(const ToolInput& task, const PathMap& /*path_map*/) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  for (auto& out : task.output) {
    fs::copy(fs::path(file_util::get_file_path({task.input.at(0)})),
             fs::path(file_util::get_file_path({out})), fs::copy_options::overwrite_existing);
  }
  return true;
}

GameCntTool::GameCntTool() : Tool("game-cnt") {}

bool GameCntTool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  compile_game_count(task.input.at(0), path_map.output_prefix);
  return true;
}

TextTool::TextTool() : Tool("text") {}

bool TextTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }

  std::vector<std::string> deps;
  std::vector<GameTextDefinitionFile> files;
  open_text_project("text", task.input.at(0), files);
  for (auto& file : files) {
    deps.push_back(path_map.apply_remaps(file.file_path));
  }
  return Tool::needs_run({task.input, deps, task.output, task.arg}, path_map);
}

bool TextTool::run(const ToolInput& task, const PathMap& path_map) {
  GameTextDB db;
  std::vector<GameTextDefinitionFile> files;
  open_text_project("text", task.input.at(0), files);
  for (auto& file : files) {
    file.file_path = path_map.apply_remaps(file.file_path);
  }
  compile_game_text(files, db, path_map.output_prefix);
  return true;
}

GroupTool::GroupTool() : Tool("group") {}

bool GroupTool::run(const ToolInput&, const PathMap& /*path_map*/) {
  return true;
}

void enumerate_subtitle_project_files(const std::string& tool_name,
                                      const std::string& file_path,
                                      const PathMap& path_map,
                                      std::vector<GameSubtitleDefinitionFile>& files,
                                      std::vector<std::string>& deps) {
  open_subtitle_project(tool_name, file_path, files);
  for (auto& file : files) {
    deps.push_back(path_map.apply_remaps(file.lines_path));
    deps.push_back(path_map.apply_remaps(file.meta_path));
    if (file.lines_base_path) {
      deps.push_back(path_map.apply_remaps(file.lines_base_path.value()));
    }
    if (file.meta_base_path) {
      deps.push_back(path_map.apply_remaps(file.meta_base_path.value()));
    }
  }
}

void run_subtitle_project_files(const std::string& tool_name,
                                const std::string& file_path,
                                const PathMap& path_map,
                                std::vector<GameSubtitleDefinitionFile>& files) {
  open_subtitle_project(tool_name, file_path, files);
  for (auto& file : files) {
    file.lines_path = path_map.apply_remaps(file.lines_path);
    file.meta_path = path_map.apply_remaps(file.meta_path);
    if (file.lines_base_path) {
      file.lines_base_path = path_map.apply_remaps(file.lines_base_path.value());
    }
    if (file.meta_base_path) {
      file.meta_base_path = path_map.apply_remaps(file.meta_base_path.value());
    }
  }
}

SubtitleTool::SubtitleTool() : Tool("subtitle") {}

bool SubtitleTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  std::vector<GameSubtitleDefinitionFile> files;
  std::vector<std::string> deps;
  enumerate_subtitle_project_files(name(), task.input.at(0), path_map, files, deps);
  return Tool::needs_run({task.input, deps, task.output, task.arg}, path_map);
}

bool SubtitleTool::run(const ToolInput& task, const PathMap& path_map) {
  GameSubtitleDB db;
  db.m_subtitle_version = GameSubtitleDB::SubtitleFormat::V1;
  std::vector<GameSubtitleDefinitionFile> files;
  run_subtitle_project_files(name(), task.input.at(0), path_map, files);
  compile_game_subtitles(files, db, path_map.output_prefix);
  return true;
}

SubtitleV2Tool::SubtitleV2Tool() : Tool("subtitle-v2") {}

bool SubtitleV2Tool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() != 1) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  std::vector<GameSubtitleDefinitionFile> files;
  std::vector<std::string> deps;
  enumerate_subtitle_project_files(name(), task.input.at(0), path_map, files, deps);
  return Tool::needs_run({task.input, deps, task.output, task.arg}, path_map);
}

bool SubtitleV2Tool::run(const ToolInput& task, const PathMap& path_map) {
  GameSubtitleDB db;
  db.m_subtitle_version = GameSubtitleDB::SubtitleFormat::V2;
  std::vector<GameSubtitleDefinitionFile> files;
  run_subtitle_project_files(name(), task.input.at(0), path_map, files);
  compile_game_subtitles(files, db, path_map.output_prefix);
  return true;
}

BuildLevelTool::BuildLevelTool() : Tool("build-level") {}

bool BuildLevelTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto deps = get_build_level_deps(task.input.at(0));
  auto rerun = task.input.at(1) == "#t";
  std::vector in = {task.input.at(0)};
  return rerun || Tool::needs_run({in, deps, task.output, task.arg}, path_map);
}

bool BuildLevelTool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto gen_fr3 = task.input.at(2) == "#t";
  return jak1::run_build_level(task.input.at(0), task.output.at(0), path_map.output_prefix,
                               gen_fr3);
}

BuildLevel2Tool::BuildLevel2Tool() : Tool("build-level2") {}

bool BuildLevel2Tool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto deps = get_build_level_deps(task.input.at(0));
  auto rerun = task.input.at(1) == "#t";
  std::vector in = {task.input.at(0)};
  return rerun || Tool::needs_run({in, deps, task.output, task.arg}, path_map);
}

bool BuildLevel2Tool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto gen_fr3 = task.input.at(2) == "#t";
  return jak2::run_build_level(task.input.at(0), task.output.at(0), path_map.output_prefix,
                               gen_fr3);
}

BuildLevel3Tool::BuildLevel3Tool() : Tool("build-level3") {}

bool BuildLevel3Tool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto deps = get_build_level_deps(task.input.at(0));
  auto rerun = task.input.at(1) == "#t";
  std::vector in = {task.input.at(0)};
  return rerun || Tool::needs_run({in, deps, task.output, task.arg}, path_map);
}

bool BuildLevel3Tool::run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 3) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto gen_fr3 = task.input.at(2) == "#t";
  return jak3::run_build_level(task.input.at(0), task.output.at(0), path_map.output_prefix,
                               gen_fr3);
}

BuildActorTool::BuildActorTool() : Tool("build-actor") {}

bool BuildActorTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 8) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto rerun = task.input.at(2) == "#t";
  std::vector deps{task.input.at(0)};
  return rerun || Tool::needs_run({deps, deps, task.output, task.arg}, path_map);
}

bool BuildActorTool::run(const ToolInput& task, const PathMap& path_map) {
  (void)path_map;
  if (task.input.size() > 8) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  jak1::BuildActorParams1 params;
  params.gen_collide_mesh = task.input.at(1) == "#t";
  if (task.input.at(3) == "#f") {
    params.texture_bucket = -1;
  } else {
    try {
      params.texture_bucket = static_cast<s8>(std::stoi(task.input.at(3)));
    } catch (std::invalid_argument&) {
      throw std::runtime_error("[build-actor] texture-bucket must be #f or a valid integer.");
    }
  }
  params.framerate = std::stof(task.input.at(4));
  if (task.input.at(5) != "#f") {
    params.master_art_group = task.input.at(5);
  }
  auto master_ag_list = m_reader.read_from_string(task.input.at(6));
  // e.g. ((jakb-board-stance 180) (jakb-board-airwalk 181))
  if (!master_ag_list.as_pair()->cdr.is_empty_list()) {
    std::map<std::string, int> master_ag_map;
    goos::for_each_in_list(master_ag_list.as_pair()->cdr.as_pair()->car,
                           [&](const goos::Object& o) {
                             auto map = o.as_pair();
                             auto ja = std::string(map->car.as_symbol().name_ptr);
                             auto idx = map->cdr.as_pair()->car.as_int();
                             master_ag_map.insert({ja, idx});
                           });
    params.master_ag_map = master_ag_map;
  }
  if (task.input.at(7) != "6") {
    params.joint_channel = std::stoi(task.input.at(7));
  }
  return jak1::run_build_actor(task.input.at(0), task.output.at(0), params);
}

BuildActor2Tool::BuildActor2Tool() : Tool("build-actor2") {}

bool BuildActor2Tool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 9) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto rerun = task.input.at(2) == "#t";
  std::vector deps{task.input.at(0)};
  return rerun || Tool::needs_run({deps, deps, task.output, task.arg}, path_map);
}

bool BuildActor2Tool::run(const ToolInput& task, const PathMap& path_map) {
  (void)path_map;
  if (task.input.size() > 9) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  jak2::BuildActorParams2 params;
  params.native_anim_header = task.input.size() > 8 && task.input.at(8) == "#t";
  params.gen_collide_mesh = task.input.at(1) == "#t";
  if (task.input.at(3) == "#f") {
    params.texture_bucket = -1;
  } else {
    try {
      params.texture_bucket = static_cast<s8>(std::stoi(task.input.at(3)));
    } catch (std::invalid_argument&) {
      throw std::runtime_error("[build-actor2] texture-bucket must be #f or a valid integer.");
    }
  }
  params.framerate = std::stof(task.input.at(4));
  if (task.input.at(5) != "#f") {
    params.master_art_group = task.input.at(5);
  }
  auto master_ag_list = m_reader.read_from_string(task.input.at(6));
  if (!master_ag_list.as_pair()->cdr.is_empty_list()) {
    std::map<std::string, int> master_ag_map;
    goos::for_each_in_list(master_ag_list.as_pair()->cdr.as_pair()->car,
                           [&](const goos::Object& o) {
                             auto map = o.as_pair();
                             auto ja = std::string(map->car.as_symbol().name_ptr);
                             auto idx = map->cdr.as_pair()->car.as_int();
                             master_ag_map.insert({ja, idx});
                           });
    params.master_ag_map = master_ag_map;
  }
  if (task.input.at(7) != "6") {
    params.joint_channel = std::stoi(task.input.at(7));
  }
  return jak2::run_build_actor(task.input.at(0), task.output.at(0), params);
}

BuildActor3Tool::BuildActor3Tool() : Tool("build-actor3") {}

bool BuildActor3Tool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() > 8) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  auto rerun = task.input.at(2) == "#t";
  std::vector deps{task.input.at(0)};
  return rerun || Tool::needs_run({deps, deps, task.output, task.arg}, path_map);
}

bool BuildActor3Tool::run(const ToolInput& task, const PathMap& path_map) {
  (void)path_map;
  if (task.input.size() > 8) {
    throw std::runtime_error(fmt::format("Invalid amount of inputs to {} tool", name()));
  }
  jak3::BuildActorParams3 params;
  params.gen_collide_mesh = task.input.at(1) == "#t";
  if (task.input.at(3) == "#f") {
    params.texture_bucket = -1;
  } else {
    try {
      params.texture_bucket = static_cast<s8>(std::stoi(task.input.at(3)));
    } catch (std::invalid_argument&) {
      throw std::runtime_error("[build-actor3] texture-bucket must be #f or a valid integer.");
    }
  }
  params.framerate = std::stof(task.input.at(4));
  if (task.input.at(5) != "#f") {
    params.master_art_group = task.input.at(5);
  }
  auto master_ag_list = m_reader.read_from_string(task.input.at(6));
  if (!master_ag_list.as_pair()->cdr.is_empty_list()) {
    std::map<std::string, int> master_ag_map;
    goos::for_each_in_list(master_ag_list.as_pair()->cdr.as_pair()->car,
                           [&](const goos::Object& o) {
                             auto map = o.as_pair();
                             auto ja = std::string(map->car.as_symbol().name_ptr);
                             auto idx = map->cdr.as_pair()->car.as_int();
                             master_ag_map.insert({ja, idx});
                           });
    params.master_ag_map = master_ag_map;
  }
  if (task.input.at(7) != "6") {
    params.joint_channel = std::stoi(task.input.at(7));
  }
  return jak3::run_build_actor(task.input.at(0), task.output.at(0), params);
}

namespace {
// Parses a quoted GOOS list of symbol names, e.g. '(board-charge board-launch), from its
// printed-string form. Used by build-sbk/append-sbk to read the (optional) list of sound
// names that should be pulled out of metadata.txt - the same pattern BuildActorTool uses to
// parse :master-ag-map. An empty result means "no filter" (use every sound in metadata.txt).
std::vector<std::string> parse_name_list(goos::Reader& reader, const std::string& text) {
  std::vector<std::string> names;
  auto list = reader.read_from_string(text);
  if (!list.as_pair()->cdr.is_empty_list()) {
    goos::for_each_in_list(list.as_pair()->cdr.as_pair()->car, [&](const goos::Object& o) {
      names.push_back(std::string(o.as_symbol().name_ptr));
    });
  }
  return names;
}
}  // namespace

BuildSbkTool::BuildSbkTool() : Tool("build-sbk") {}

bool BuildSbkTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.empty()) {
    throw std::runtime_error("[build-sbk] Expected at least 1 input (source dir)");
  }
  bool force = task.input.size() > 1 && task.input.at(1) == "#t";
  std::vector<std::string> deps{task.input.at(0)};
  return force || Tool::needs_run({deps, deps, task.output, task.arg}, path_map);
}

bool BuildSbkTool::run(const ToolInput& task, const PathMap&) {
  if (task.input.empty()) {
    throw std::runtime_error("[build-sbk] Expected at least 1 input (source dir)");
  }

  sbk::BuildOptions opts;
  if (task.input.size() > 2) {
    opts.bank_id = std::stoi(task.input.at(2));
  }
  if (task.input.size() > 3) {
    opts.jak1_format = task.input.at(3) == "#t";
  }
  std::vector<std::string> only_names;
  if (task.input.size() > 4) {
    only_names = parse_name_list(m_reader, task.input.at(4));
  }

  sbk::create_sbk_from_dir(file_util::get_file_path({task.input.at(0)}),
                           file_util::get_file_path({task.output.at(0)}), opts, only_names);
  return true;
}

AppendSbkTool::AppendSbkTool() : Tool("append-sbk") {}

bool AppendSbkTool::needs_run(const ToolInput& task, const PathMap& path_map) {
  if (task.input.size() < 2) {
    throw std::runtime_error("[append-sbk] Expected at least 2 inputs (base SBK + source dir)");
  }
  bool force = task.input.size() > 2 && task.input.at(2) == "#t";
  std::vector<std::string> deps{task.input.at(0), task.input.at(1)};
  return force || Tool::needs_run({deps, deps, task.output, task.arg}, path_map);
}

bool AppendSbkTool::run(const ToolInput& task, const PathMap&) {
  if (task.input.size() < 2) {
    throw std::runtime_error("[append-sbk] Expected at least 2 inputs (base SBK + source dir)");
  }

  std::vector<std::string> only_names;
  if (task.input.size() > 3) {
    only_names = parse_name_list(m_reader, task.input.at(3));
  }

  sbk::append_sbk_from_dir(file_util::get_file_path({task.input.at(0)}),
                           file_util::get_file_path({task.input.at(1)}),
                           file_util::get_file_path({task.output.at(0)}), only_names);
  return true;
}
namespace {
// MOD haven-city-rebellion: a Jak 3 VAG directory name (42 bits: two halves of 4 characters in
// base 38, A-Z 1-26, 0-9 27-36, '-' 37, space 0; game/overlord/jak3/isocommon.cpp) back to text.
std::string unpack_jak3_vag_name(u64 packed) {
  std::string out;
  for (u64 half : {(packed >> 21) & 0x1fffff, packed & 0x1fffff}) {
    char cs[4];
    for (int i = 3; i >= 0; i--) {
      u64 v = half % 38;
      half /= 38;
      cs[i] = v == 0 ? ' ' : v <= 26 ? (char)('A' + v - 1) : v <= 36 ? (char)('0' + v - 27) : '-';
    }
    out.append(cs, 4);
  }
  return out;
}

// a field of a VAG header: big endian after "VAGp", little endian after "pGAV"
u32 jak3_vag_header_field(const u8* header, int offset) {
  const u8* p = header + offset;
  if (memcmp(header, "VAGp", 4) == 0) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
  }
  return ((u32)p[3] << 24) | ((u32)p[2] << 16) | ((u32)p[1] << 8) | p[0];
}

// size bytes of a big file from offset (only the lines are read)
std::vector<u8> read_jak3_wad_range(const fs::path& path, size_t offset, size_t size) {
  std::vector<u8> out(size);
  FILE* fp = file_util::open_file(path, "rb");
  if (!fp || fseek(fp, (long)offset, SEEK_SET) != 0 || fread(out.data(), 1, size, fp) != size) {
    if (fp) {
      fclose(fp);
    }
    throw std::runtime_error(fmt::format("[pack-jak3-vags] failed to read {}", path.string()));
  }
  fclose(fp);
  return out;
}
}  // namespace

/*!
 * A Jak 3 line ends with an "end" frame (ADPCM flag 1) and a closing frame (flag 7); Jak 2's lines
 * have flag 0 throughout, and Jak 2's overlord ends a stream by its size: the end flag stopped the
 * voice before the overlord saw the line end, so the line never finished and held the guard voice
 * channel. Drops the closing frames, clears the end flags and shrinks the header's size to match.
 * Modifies line (VAG header and ADPCM data) in place.
 */
void strip_jak3_vag_end(std::vector<u8>& line) {
  size_t end = line.size();
  while (end >= 0x30 + 16 && line[end - 16 + 1] == 7) {
    end -= 16;
  }
  line.resize(end);
  for (size_t f = 0x30; f + 16 <= line.size(); f += 16) {
    line[f + 1] &= (u8)~1;
  }
  u32 size = (u32)(line.size() - 0x30);
  bool big_endian = memcmp(line.data(), "VAGp", 4) == 0;
  for (int i = 0; i < 4; i++) {
    line[12 + (big_endian ? i : 3 - i)] = (u8)(size >> (24 - 8 * i));
  }
}

PackJak3VagsTool::PackJak3VagsTool() : Tool("pack-jak3-vags") {}

/*!
 * in: Jak 3's VAGDIR.AYB, then one or more of Jak 3's language wads (VAGWAD.ENG first, the
 * fallback). arg: the lines, by name (grds101a ...). out: the Jak 2 directory (VAGDIRM.AYB), then
 * a wad per language (VAGWADM.<language>): from Jak 3's wad of the same language when it is an
 * input, else from the first. A line has one start sector in every language, so each takes the
 * room of its longest language in every wad (the overlord reads its size from its own header).
 * Jak 3's directory: a 16 byte header (count at 12), then a 64-bit entry per line: name (42 bits),
 * stereo (bit 42), international (bit 43), sample rate index (44-47), start in 32 KB pages (48-63);
 * a line is its VAG header (0x30 bytes, data size at 12, sample rate at 16) and its ADPCM data.
 * Jak 2's: a count, then {8 characters, start in 2048 byte sectors, flags (1: stereo)}; its overlord
 * reads the sample rate from the line's own header. Only mono lines of the language wads are
 * packed (Jak 3's guard lines are all such).
 */
bool PackJak3VagsTool::run(const ToolInput& task, const PathMap&) {
  if (task.input.size() < 2 || task.output.size() < 2) {
    throw std::runtime_error("[pack-jak3-vags] Expected a directory and wads in, a directory and wads out");
  }
  auto dir = file_util::read_binary_file(file_util::get_file_path({task.input.at(0)}));
  u32 count;
  memcpy(&count, dir.data() + 12, 4);
  std::map<std::string, u64> entries;
  for (u32 i = 0; i < count; i++) {
    u64 e;
    memcpy(&e, dir.data() + 16 + i * 8, 8);
    auto name = unpack_jak3_vag_name(e & ((1ull << 42) - 1));
    while (!name.empty() && name.back() == ' ') {
      name.pop_back();
    }
    entries[name] = e;
  }

  // the wad of each output language: Jak 3's of that language when given, else the first given
  std::map<std::string, fs::path> src_wads;
  for (size_t i = 1; i < task.input.size(); i++) {
    auto path = file_util::get_file_path({task.input.at(i)});
    src_wads[fs::path(path).extension().string()] = path;
  }
  auto fallback = file_util::get_file_path({task.input.at(1)});

  std::vector<std::string> names;
  goos::for_each_in_list(task.arg, [&](const goos::Object& o) {
    auto name = o.print();
    for (auto& c : name) {
      c = (char)toupper(c);
    }
    names.push_back(name);
  });
  if (names.size() > 2728) {
    throw std::runtime_error("[pack-jak3-vags] more lines than a Jak 2 VAG directory holds");
  }

  constexpr size_t kPage = 0x8000;
  constexpr size_t kSector = 2048;
  std::vector<u8> out_dir(4 + names.size() * 16, 0);
  u32 n = (u32)names.size();
  memcpy(out_dir.data(), &n, 4);
  // each output language's source wad
  std::vector<fs::path> srcs;
  for (size_t w = 1; w < task.output.size(); w++) {
    auto lang = fs::path(task.output.at(w)).extension().string();
    srcs.push_back(src_wads.count(lang) ? src_wads.at(lang) : fs::path(fallback));
  }
  std::vector<std::vector<u8>> wads(srcs.size());
  size_t sector_pos = 0;
  for (size_t i = 0; i < names.size(); i++) {
    auto it = entries.find(names[i]);
    if (it == entries.end()) {
      throw std::runtime_error(fmt::format("[pack-jak3-vags] {} isn't a Jak 3 line", names[i]));
    }
    u64 e = it->second;
    if ((e >> 42) & 3) {
      throw std::runtime_error(fmt::format("[pack-jak3-vags] {} is stereo or international", names[i]));
    }
    // the directory: 8 characters, space padded, the start sector, mono
    u8* entry = out_dir.data() + 4 + i * 16;
    memset(entry, ' ', 8);
    memcpy(entry, names[i].data(), std::min<size_t>(8, names[i].size()));
    u32 sector = (u32)(sector_pos / kSector);
    memcpy(entry + 8, &sector, 4);
    size_t start = (size_t)(e >> 48) * kPage;
    size_t room = 0;
    for (size_t w = 0; w < srcs.size(); w++) {
      auto header = read_jak3_wad_range(srcs[w], start, 0x30);
      auto line = read_jak3_wad_range(srcs[w], start, 0x30 + jak3_vag_header_field(header.data(), 12));
      strip_jak3_vag_end(line);
      wads[w].insert(wads[w].end(), line.begin(), line.end());
      room = std::max(room, (line.size() + kSector - 1) / kSector * kSector);
    }
    sector_pos += room;
    for (auto& wad : wads) {
      wad.resize(sector_pos, 0);
    }
  }
  for (size_t w = 0; w < wads.size(); w++) {
    file_util::write_binary_file(file_util::get_file_path({task.output.at(w + 1)}), wads[w].data(),
                                 wads[w].size());
  }
  file_util::write_binary_file(file_util::get_file_path({task.output.at(0)}), out_dir.data(),
                               out_dir.size());
  return true;
}
