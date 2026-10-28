#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <inflatelib.h>

int main () {
  // As an example, the input contains the DEFLATE/DEFLATE64 encoded string "Hello world\n".
  size_t inputSize = 14;
  const char *input = "\xf3\x48\xcd\xc9\xc9\x57\x28\xcf\x2f\xca\x49\xe1\x02\x00";

  // Initialize outputBuffer
  size_t outputBufferSize = 4096;
  char outputBuffer[outputBufferSize];

  // Initialize stream.
  inflatelib_stream stream = { 0 };
  if (inflatelib_init(&stream) != INFLATELIB_OK)
  {
    printf("ERROR: %s\n", stream.error_msg);
    return 1;
  }

  // Setup stream to read from input. Assume the whole input
  // stream is in memory. Otherwise we need to update these values
  // and read new data as necessary inside a loop.
  stream.next_in = input;
  stream.avail_in = inputSize;

  // Decode the data from the input.
  int result = INFLATELIB_OK;
  while (result != INFLATELIB_EOF)
  {
    stream.next_out = outputBuffer;
    stream.avail_out = outputBufferSize;

    result = inflatelib_inflate64(&stream);

    if (result < INFLATELIB_OK)
    {
       printf("ERROR: %s\n", stream.error_msg);
       inflatelib_destroy(&stream);
       return 1;
    }

    if (strncmp(outputBuffer, "Hello world\n", outputBufferSize - stream.avail_out)) {
      printf("Decode failed.\n");
      return 1;
    }
  }

  // Discard stream.
  inflatelib_destroy(&stream);

  return 0;
};
