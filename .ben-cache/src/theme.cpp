#include "ben_common.hpp"

SheafTheme theme__dark() {
  BEN_TRACE_FN("theme__dark", "src/theme.ben", 26);
  BEN_TRACE_LINE(27);
  return SheafTheme{true, ui__rgb(static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL)), ui__rgb(static_cast<int64_t>(30LL), static_cast<int64_t>(30LL), static_cast<int64_t>(32LL)), ui__rgb(static_cast<int64_t>(51LL), static_cast<int64_t>(52LL), static_cast<int64_t>(56LL)), ui__rgb(static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(24LL)), ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(42LL), static_cast<int64_t>(45LL)), ui__rgb(static_cast<int64_t>(43LL), static_cast<int64_t>(45LL), static_cast<int64_t>(48LL)), ui__rgb(static_cast<int64_t>(54LL), static_cast<int64_t>(54LL), static_cast<int64_t>(58LL)), ui__rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(245LL), static_cast<int64_t>(247LL)), ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(156LL), static_cast<int64_t>(162LL)), ui__rgb(static_cast<int64_t>(112LL), static_cast<int64_t>(112LL), static_cast<int64_t>(118LL)), ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(48LL), static_cast<int64_t>(52LL)), static_cast<int64_t>(59LL), static_cast<int64_t>(32LL), static_cast<int64_t>(248LL), static_cast<int64_t>(304LL), static_cast<int64_t>(169LL), static_cast<int64_t>(7LL), static_cast<int64_t>(14LL)};
}

SheafTheme theme__light() {
  BEN_TRACE_FN("theme__light", "src/theme.ben", 48);
  BEN_TRACE_LINE(49);
  return SheafTheme{false, ui__rgb(static_cast<int64_t>(0LL), static_cast<int64_t>(122LL), static_cast<int64_t>(255LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ui__rgb(static_cast<int64_t>(244LL), static_cast<int64_t>(244LL), static_cast<int64_t>(246LL)), ui__rgb(static_cast<int64_t>(236LL), static_cast<int64_t>(236LL), static_cast<int64_t>(240LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ui__rgb(static_cast<int64_t>(249LL), static_cast<int64_t>(249LL), static_cast<int64_t>(250LL)), ui__rgb(static_cast<int64_t>(210LL), static_cast<int64_t>(212LL), static_cast<int64_t>(216LL)), ui__rgb(static_cast<int64_t>(29LL), static_cast<int64_t>(29LL), static_cast<int64_t>(31LL)), ui__rgb(static_cast<int64_t>(110LL), static_cast<int64_t>(110LL), static_cast<int64_t>(116LL)), ui__rgb(static_cast<int64_t>(138LL), static_cast<int64_t>(138LL), static_cast<int64_t>(144LL)), ui__rgb(static_cast<int64_t>(232LL), static_cast<int64_t>(232LL), static_cast<int64_t>(236LL)), static_cast<int64_t>(59LL), static_cast<int64_t>(32LL), static_cast<int64_t>(248LL), static_cast<int64_t>(304LL), static_cast<int64_t>(169LL), static_cast<int64_t>(7LL), static_cast<int64_t>(14LL)};
}

SheafTheme theme__for_mode(const ben::String& mode) {
  BEN_TRACE_FN("theme__for_mode", "src/theme.ben", 70);
  BEN_TRACE_LINE(71);
  if ((mode == ben::String("light"))) {
    return theme__light();
  }
  BEN_TRACE_LINE(73);
  return theme__dark();
}

