#include "Argon2PasswordHasher.hpp"

#include "config/Config.hpp"

#include <argon2.h>

#include <random>
#include <vector>
#include <stdexcept>

static std::vector<uint8_t> generateSalt() {

    std::vector<uint8_t> salt(Config::Auth::PASSWORD_SALT_SIZE);

    std::random_device rd;

    for (int i = 0; i < Config::Auth::PASSWORD_SALT_SIZE; i++) {

        salt[i] = static_cast<uint8_t>(rd());}

    return salt;
}

std::string Argon2PasswordHasher::hash(
    const std::string& password
) {

    std::vector<uint8_t> salt =
        generateSalt();

    char encoded[256];

    int result = argon2id_hash_encoded(
        Config::Auth::PASSWORD_HASH_ITERATIONS,
        Config::Auth::PASSWORD_HASH_MEMORY,
        Config::Auth::PASSWORD_HASH_PARALLELISM,
        password.c_str(),
        password.size(),
        salt.data(),
        salt.size(),
        32,
        encoded,
        sizeof(encoded)
    );

    if (result != ARGON2_OK) {

        throw std::runtime_error(
            std::string("Argon2 hashing failed: ")
            + argon2_error_message(result)
        );
    }

    return {encoded};
}

bool Argon2PasswordHasher::verify(
    const std::string& password,
    const std::string& storedHash
) {

    return argon2id_verify(
        storedHash.c_str(),
        password.c_str(),
        password.size()
    ) == ARGON2_OK;
}

std::string Argon2PasswordHasher::name() const {

    return "argon2id";
}