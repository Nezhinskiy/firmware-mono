#include <catch2/catch_test_macros.hpp>
#include <initializer_list>

#include "go_display_geometry.h"

TEST_CASE("Status battery bars match the mobile app levels") {
  using go_display_geometry::battery_bars;
  CHECK(battery_bars(0) == 0);
  CHECK(battery_bars(10) == 0);
  CHECK(battery_bars(11) == 1);
  CHECK(battery_bars(30) == 1);
  CHECK(battery_bars(31) == 2);
  CHECK(battery_bars(50) == 2);
  CHECK(battery_bars(60) == 2);
  CHECK(battery_bars(61) == 3);
  CHECK(battery_bars(90) == 3);
  CHECK(battery_bars(91) == 4);
  CHECK(battery_bars(95) == 4);
  CHECK(battery_bars(100) == 4);
}

TEST_CASE("Status group preserves visible gaps across battery, charging, and plug icons") {
  for (const int battery_width : {10, go_display_geometry::BATTERY_WIDTH}) {
    for (const int plug_width : {0, 8}) {
      CAPTURE(battery_width, plug_width);
      const auto layout =
          go_display_geometry::status_right_layout(128, battery_width, plug_width, 4, 2);
      CHECK(layout.battery_left + battery_width == 128);
      const int neighbor_left = plug_width > 0 ? layout.plug_left : layout.battery_left;
      CHECK(neighbor_left - (layout.tracking_center + 2) - 1 == 4);
      if (plug_width > 0) {
        CHECK(layout.battery_left - (layout.plug_left + plug_width) == 4);
      }
      CHECK(layout.tracking_center - 3 > 68 + 4);
    }
  }
}

TEST_CASE("Display geometry selects the body-only partial span") {
  const auto region = go_display_geometry::partial_region(false);

  CHECK(region.y == 18);
  CHECK(region.height == 232);
  CHECK(region.byte_offset == 288);
  CHECK(region.byte_count == 3712);
  CHECK(region.byte_offset + region.byte_count == go_display_geometry::PHYSICAL_BYTES);
}

TEST_CASE("Display geometry selects the full-canvas partial span") {
  const auto region = go_display_geometry::partial_region(true);

  CHECK(region.y == 0);
  CHECK(region.height == 250);
  CHECK(region.byte_offset == 0);
  CHECK(region.byte_count == 4000);
  CHECK(region.byte_count < go_display_geometry::RENDER_BYTES);
}
