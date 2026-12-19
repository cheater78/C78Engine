#pragma once

// This ignores all warnings raised inside External headers
#ifdef _MSC_VER
#pragma warning(push, 0)
#endif
#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/format.h>
#include <spdlog/sinks/ringbuffer_sink.h>
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif
//----