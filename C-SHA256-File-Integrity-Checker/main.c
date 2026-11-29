/*
 * SHA-256 file integrity checker
 *
 * Build with GCC and the OpenSSL development library. On Ubuntu or
 * GitHub Codespaces, install the dependencies if needed:
 *   sudo apt-get update
 *   sudo apt-get install build-essential libssl-dev
 *
 * Build and test from this directory:
 *   gcc -std=c11 -Wall -Wextra -pedantic main.c -o check_file -lcrypto
 *   printf 'abc' > sha256-demo.txt
 *   ./check_file sha256-demo.txt ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
 *
 * Expected result: File is unchanged.
 * Change the file with "printf 'abcd' > sha256-demo.txt", then repeat
 * the same ./check_file command. Expected result: File has changed.
 *
 * For your own file, supply a SHA-256 hash from a trusted source
 * or one you recorded while the file was known to be correct.
 * Exit codes: 0 = match, 1 = error, 2 = mismatch.
 */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

#define HASH_LENGTH 64

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <expected_sha256>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    const char *expected = argv[2];

    if (strlen(expected) != HASH_LENGTH ||
        strspn(expected, "0123456789abcdefABCDEF") != HASH_LENGTH) {
        fprintf(stderr, "Expected SHA-256 must contain 64 hexadecimal characters.\n");
        return 1;
    }

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return 1;
    }

    EVP_MD_CTX *context = EVP_MD_CTX_new();
    if (context == NULL || EVP_DigestInit_ex(context, EVP_sha256(), NULL) != 1) {
        fprintf(stderr, "Could not initialize SHA-256.\n");
        EVP_MD_CTX_free(context);
        fclose(file);
        return 1;
    }

    unsigned char buffer[4096];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        if (EVP_DigestUpdate(context, buffer, bytesRead) != 1) {
            fprintf(stderr, "Could not update SHA-256.\n");
            EVP_MD_CTX_free(context);
            fclose(file);
            return 1;
        }
    }

    int readError = ferror(file);
    fclose(file);
    if (readError) {
        fprintf(stderr, "Could not read file: %s\n", filename);
        EVP_MD_CTX_free(context);
        return 1;
    }

    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digestLength;
    int finished = EVP_DigestFinal_ex(context, digest, &digestLength);
    EVP_MD_CTX_free(context);

    if (finished != 1 || digestLength != HASH_LENGTH / 2) {
        fprintf(stderr, "Could not finish SHA-256 calculation.\n");
        return 1;
    }

    char actualHash[HASH_LENGTH + 1];
    for (unsigned int i = 0; i < digestLength; i++) {
        snprintf(actualHash + 2 * i, 3, "%02x", (unsigned int)digest[i]);
    }

    char normalizedHash[HASH_LENGTH + 1];
    for (int i = 0; i < HASH_LENGTH; i++) {
        normalizedHash[i] = (char)tolower((unsigned char)expected[i]);
    }
    normalizedHash[HASH_LENGTH] = '\0';

    printf("Expected SHA-256:   %s\n", normalizedHash);
    printf("Calculated SHA-256: %s\n", actualHash);

    if (strcmp(actualHash, normalizedHash) == 0) {
        puts("Result: File is unchanged.");
        return 0;
    }

    puts("Result: File has changed.");
    return 2;
}
