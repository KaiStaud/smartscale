#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <streambuf>
#include <string>

#include "display_drivers/FakeDisplay.hpp"
#include "display_drivers/IDisplay.hpp"
#include "framebuffer/framebuffer.hpp"
#include "framebuffer/framebuffer_config.hpp"

using smartscale::DisplayError;
using smartscale::display_drivers::PresentationError;

using smartscale::Framebuffer;
using smartscale::FramebufferError;

using smartscale::display_drivers::FakeDisplay;

TEST_CASE("FakeDisplay rejects present before initialization",
          "[FakeDisplay]") {
  const Framebuffer framebuffer;
  FakeDisplay display;

  CHECK(display.present(framebuffer.view()) == DisplayError::kNotInitialized);
}

TEST_CASE("FakeDisplay leaves the stream unchanged without a frame",
          "[FakeDisplay]") {
  FakeDisplay display;
  std::ostringstream output;
  output << "prefix";

  CHECK(display.print(output) == PresentationError::kNoFrameAvailable);
  CHECK(output.str() == "prefix");

  REQUIRE(display.initialize() == DisplayError::kOk);
  CHECK(display.print(output) == PresentationError::kNoFrameAvailable);
  CHECK(output.str() == "prefix");
}

TEST_CASE("FakeDisplay accepts a valid frame and preserves its source",
          "[FakeDisplay]") {
  Framebuffer framebuffer;
  auto view = framebuffer.view();
  const Framebuffer& source = framebuffer;
  const int last_x = smartscale::FRAMEBUFFER_WIDTH - 1;
  const int last_y = smartscale::FRAMEBUFFER_HEIGHT - 1;
  FakeDisplay display;

  REQUIRE(view.setPixel(last_x, last_y, true) == FramebufferError::kOk);
  REQUIRE(display.initialize() == DisplayError::kOk);
  CHECK(display.present(source.view()) == DisplayError::kOk);
  CHECK(view.getPixel(last_x, last_y) == true);
  CHECK(view.getPixel(last_x - 1, last_y) == false);
}

TEST_CASE("FakeDisplay prints its own copy of the frame", "[FakeDisplay]") {
  FakeDisplay display;
  REQUIRE(display.initialize() == DisplayError::kOk);
  {
    Framebuffer framebuffer;
    auto view = framebuffer.view();
    const Framebuffer& source = framebuffer;
    REQUIRE(view.setPixel(0, 0, true) == FramebufferError::kOk);
    REQUIRE(view.setPixel(7, 0, true) == FramebufferError::kOk);
    REQUIRE(view.setPixel(8, 0, true) == FramebufferError::kOk);
    REQUIRE(view.setPixel(smartscale::FRAMEBUFFER_WIDTH - 1,
                          smartscale::FRAMEBUFFER_HEIGHT - 1,
                          true) == FramebufferError::kOk);

    REQUIRE(display.present(source.view()) == DisplayError::kOk);
    REQUIRE(view.setPixel(0, 0, false) == FramebufferError::kOk);
  }

  std::string white_row(smartscale::FRAMEBUFFER_WIDTH, '.');
  white_row += '\n';
  std::string expected;
  for (int y = 0; y < smartscale::FRAMEBUFFER_HEIGHT; ++y) {
    expected += white_row;
  }
  expected[0] = '#';
  expected[7] = '#';
  expected[8] = '#';
  expected[expected.size() - 2] = '#';

  std::ostringstream output;
  REQUIRE(display.print(output) == PresentationError::kNoError);
  REQUIRE(output.str().size() == expected.size());
  CHECK(output.str() == expected);
}

TEST_CASE("FakeDisplay reports an output stream failure", "[FakeDisplay]") {
  const Framebuffer framebuffer;
  FakeDisplay display;
  REQUIRE(display.initialize() == DisplayError::kOk);
  REQUIRE(display.present(framebuffer.view()) == DisplayError::kOk);

  std::ostringstream output;
  output.setstate(std::ios::badbit);
  CHECK(display.print(output) == PresentationError::kStreamError);
}

TEST_CASE("FakeDisplay converts a stream exception into a transport error",
          "[FakeDisplay]") {
  class RejectingStreamBuffer final : public std::streambuf {
    int_type overflow(int_type) override { return traits_type::eof(); }
  };

  const Framebuffer framebuffer;
  FakeDisplay display;
  REQUIRE(display.initialize() == DisplayError::kOk);
  REQUIRE(display.present(framebuffer.view()) == DisplayError::kOk);

  RejectingStreamBuffer buffer;
  std::ostream output(&buffer);
  output.exceptions(std::ios::badbit);

  REQUIRE(output.good());
  CHECK(display.print(output) == PresentationError::kStreamError);
  CHECK(output.bad());
}
