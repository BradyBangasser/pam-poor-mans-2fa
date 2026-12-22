#include <openssl/evp.h>

#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

#include "keymgr.h"
#include "tpr.h"

int main(int argc, char *argv[]) {
  char buffer[5] = {0};
  uint16_t cts = 0;
  uint16_t crand = 0;
  EVP_PKEY *key = NULL;

  /*
  memcpy(buffer, argv[1], 4);
  crand = strtol(buffer, NULL, 16);

  memcpy(buffer, argv[1] + 4, 4);
  cts = strtol(buffer, NULL, 16);
  */

  key = load_pkey("./private.pem", "test");

  return 0;
}
