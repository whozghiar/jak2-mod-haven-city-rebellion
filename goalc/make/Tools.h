#pragma once

#include "common/goos/Reader.h"

#include "goalc/make/Tool.h"

class Compiler;

class CompilerTool : public Tool {
 public:
  CompilerTool(Compiler* compiler);
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  Compiler* m_compiler = nullptr;
};

class DgoTool : public Tool {
 public:
  DgoTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  std::vector<std::string> get_additional_dependencies(const ToolInput&,
                                                       const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};

class TpageDirTool : public Tool {
 public:
  TpageDirTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
};

class CopyTool : public Tool {
 public:
  CopyTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
};

class GameCntTool : public Tool {
 public:
  GameCntTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
};

class TextTool : public Tool {
 public:
  TextTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class GroupTool : public Tool {
 public:
  GroupTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
};

class SubtitleTool : public Tool {
 public:
  SubtitleTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class SubtitleV2Tool : public Tool {
 public:
  SubtitleV2Tool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class BuildLevelTool : public Tool {
 public:
  BuildLevelTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class BuildLevel2Tool : public Tool {
 public:
  BuildLevel2Tool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class BuildLevel3Tool : public Tool {
 public:
  BuildLevel3Tool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;
};

class BuildActorTool : public Tool {
 public:
  BuildActorTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};

class BuildActor2Tool : public Tool {
 public:
  BuildActor2Tool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};

class BuildActor3Tool : public Tool {
 public:
  BuildActor3Tool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};

class BuildSbkTool : public Tool {
 public:
  BuildSbkTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};

class AppendSbkTool : public Tool {
 public:
  AppendSbkTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
  bool needs_run(const ToolInput& task, const PathMap& path_map) override;

 private:
  goos::Reader m_reader;
};
/*!
 * MOD haven-city-rebellion: pack-jak3-vags. Voice lines of Jak 3's disc packed as a second Jak 2
 * VAG directory and wads (VAGDIRM.AYB, VAGWADM.<language>), which Jak 2's overlord reads after
 * its own (game/overlord/jak2/iso.cpp). See PackJak3VagsTool::run.
 */
class PackJak3VagsTool : public Tool {
 public:
  PackJak3VagsTool();
  bool run(const ToolInput& task, const PathMap& path_map) override;
};
