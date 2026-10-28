#include <iostream>
#include <span>
#include <string_view>
#include <vector>

#include <inflatelib.hpp>

int main() {
  // As an example, the input contains the DEFLATE/DEFLATE64 encoded string "Hello world\n".
  const unsigned char inputData[] = { 0xf3, 0x48, 0xcd, 0xc9, 0xc9, 0x57, 0x28, 0xcf, 0x2f, 0xca, 0x49, 0xe1, 0x02, 0x00 };
  std::span<const std::byte> input = std::as_bytes(std::span{inputData});

  // Initialize outputBuffer.
  std::vector<std::byte> rawOutputBuffer(4096);
  std::span<std::byte> outputBuffer = rawOutputBuffer;

  // Initialize stream.
  inflatelib::stream stream;

  // Decode the data from the input.
  for (bool keepGoing = true; keepGoing;) {
    auto outputBufferCopy = outputBuffer;
    keepGoing = stream.inflate64(input, outputBufferCopy);

    std::span<std::byte> output = outputBuffer.subspan(0, outputBuffer.size() - outputBufferCopy.size());

    // for (std::byte b : output) {
    //   std::cout << static_cast<char>(b);
    // }

    std::string_view sv(reinterpret_cast<const char*>(output.data()), output.size());
    if (sv != "Hello world\n") {
      std::cout << "Decode failed." << std::endl;
      return 1;
    }
  }

  // Reset stream.
  stream.reset();

  return 0;
}
