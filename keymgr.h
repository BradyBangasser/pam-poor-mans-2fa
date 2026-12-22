#pragma once

#ifndef TPR_KEYMGR_H
#define TPR_KEYMGR_H

#include <fcntl.h>

#include <openssl/decoder.h>
#include <openssl/err.h>
#include <openssl/evp.h>

#include <string.h>

static inline EVP_PKEY *load_pkey(const char *path, const char *pw) {
  FILE *fp = NULL;
  EVP_PKEY *key = NULL;

  OSSL_DECODER_CTX *dctx = NULL;

  fp = fopen(path, "r");
  if (fp == NULL) {
    perror("Failed to open file");
    return NULL;
  }

  dctx = OSSL_DECODER_CTX_new_for_pkey(
      &key, "PEM", NULL, NULL, OSSL_KEYMGMT_SELECT_PRIVATE_KEY, NULL, NULL);

  if (dctx == NULL) {
    perror("pkey decoder ctx");
    return NULL;
  }

  if (pw != NULL) {
    OSSL_DECODER_CTX_set_passphrase(dctx, (const unsigned char *)pw,
                                    strlen(pw));
  }

  if (OSSL_DECODER_from_fp(dctx, fp) == 0) {
    EVP_PKEY_free(key);
    key = NULL;
    fprintf(stderr, "Failed to parse");
    ERR_print_errors_fp(stderr);
  }

  OSSL_DECODER_CTX_free(dctx);
  dctx = NULL;

  return key;
}

#endif
