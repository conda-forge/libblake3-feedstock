/* Checks the library against cases from upstream's test_vectors.json. The
 * largest input is long enough to go through the SIMD hash_many code. */
#include <blake3.h>
#include <stdio.h>
#include <string.h>

static const struct {
  size_t input_len;
  const char *hash;
} cases[] = {
    {0, "af1349b9f5f9a1a6a0404dea36dcc9499bcb25c9adc112b7cc9a93cae41f3262"},
    {1024, "42214739f095a406f3fc83deb889744ac00df831c10daa55189b5d121c855af7"},
    {102400, "bc3e3d41a1146b069abffad3c0d44860cf664390afce4d9661f7902e7943e085"},
};

int main(void) {
  static unsigned char input[102400];
  int failures = 0;

  for (size_t i = 0; i < sizeof(input); i++) {
    input[i] = (unsigned char)(i % 251);
  }

  for (size_t c = 0; c < sizeof(cases) / sizeof(cases[0]); c++) {
    blake3_hasher hasher;
    uint8_t out[BLAKE3_OUT_LEN];
    char hex[2 * BLAKE3_OUT_LEN + 1];

    blake3_hasher_init(&hasher);
    blake3_hasher_update(&hasher, input, cases[c].input_len);
    blake3_hasher_finalize(&hasher, out, BLAKE3_OUT_LEN);
    for (size_t i = 0; i < BLAKE3_OUT_LEN; i++) {
      snprintf(hex + 2 * i, 3, "%02x", out[i]);
    }

    if (strcmp(hex, cases[c].hash) != 0) {
      fprintf(stderr, "input_len %u: expected %s, got %s\n",
              (unsigned)cases[c].input_len, cases[c].hash, hex);
      failures++;
    }
  }

  printf("BLAKE3 %s: %d failures\n", blake3_version(), failures);
  return failures != 0;
}
