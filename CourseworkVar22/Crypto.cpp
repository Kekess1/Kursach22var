#include "Crypto.h"

#include <openssl/evp.h>
#include <openssl/rand.h>

#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>

// Размеры в байтах
static const int SALT_LEN = 16;   // 128 бит соли
static const int IV_LEN   = 16;   // 128 бит IV (размер блока AES)
static const int KEY_LEN  = 32;   // 256 бит ключа AES-256
static const int PBKDF2_ITER = 100000;  // итераций PBKDF2

// Формирование ключа AES-256 из пароля по соли (PBKDF2-HMAC-SHA256)
static bool deriveKey(const std::string& password,
                      const unsigned char* salt,
                      unsigned char* key)
{
    int ok = PKCS5_PBKDF2_HMAC(
        password.c_str(), static_cast<int>(password.length()),
        salt, SALT_LEN,
        PBKDF2_ITER,
        EVP_sha256(),
        KEY_LEN, key);
    return ok == 1;
}

std::string Crypto::encrypt(const std::string& plaintext, const std::string& password)
{
    // 1. Генерируем случайную соль и IV
    unsigned char salt[SALT_LEN];
    unsigned char iv[IV_LEN];
    if (RAND_bytes(salt, SALT_LEN) != 1) return "";
    if (RAND_bytes(iv,   IV_LEN)   != 1) return "";

    // 2. Производим ключ из пароля
    unsigned char key[KEY_LEN];
    if (!deriveKey(password, salt, key)) return "";

    // 3. Подготавливаем буфер вывода (входной размер + один блок AES в запасе)
    std::vector<unsigned char> ciphertext(plaintext.size() + EVP_MAX_BLOCK_LENGTH);
    int len = 0;
    int ciphertext_len = 0;

    // 4. Создаём и инициализируем контекст шифрования
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return "";

    bool success = false;
    do {
        if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv) != 1) break;

        if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len,
                              reinterpret_cast<const unsigned char*>(plaintext.data()),
                              static_cast<int>(plaintext.size())) != 1) break;
        ciphertext_len = len;

        if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len) != 1) break;
        ciphertext_len += len;

        success = true;
    } while (false);

    EVP_CIPHER_CTX_free(ctx);
    if (!success) return "";

    // 5. Склеиваем результат: соль + IV + шифротекст
    std::string result;
    result.reserve(SALT_LEN + IV_LEN + ciphertext_len);
    result.append(reinterpret_cast<const char*>(salt), SALT_LEN);
    result.append(reinterpret_cast<const char*>(iv),   IV_LEN);
    result.append(reinterpret_cast<const char*>(ciphertext.data()), ciphertext_len);
    return result;
}

std::string Crypto::decrypt(const std::string& ciphertext, const std::string& password)
{
    // Минимальная длина: соль + IV + 1 блок шифротекста
    if (ciphertext.size() < SALT_LEN + IV_LEN + 1) return "";

    // 1. Извлекаем соль и IV из начала
    const unsigned char* data =
        reinterpret_cast<const unsigned char*>(ciphertext.data());
    const unsigned char* salt = data;
    const unsigned char* iv   = data + SALT_LEN;
    const unsigned char* enc  = data + SALT_LEN + IV_LEN;
    int enc_len = static_cast<int>(ciphertext.size()) - SALT_LEN - IV_LEN;

    // 2. Производим ключ из пароля и соли
    unsigned char key[KEY_LEN];
    if (!deriveKey(password, salt, key)) return "";

    // 3. Подготавливаем буфер для расшифрованного текста
    std::vector<unsigned char> plaintext(enc_len + EVP_MAX_BLOCK_LENGTH);
    int len = 0;
    int plaintext_len = 0;

    // 4. Создаём и инициализируем контекст расшифрования
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return "";

    bool success = false;
    do {
        if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv) != 1) break;

        if (EVP_DecryptUpdate(ctx, plaintext.data(), &len, enc, enc_len) != 1) break;
        plaintext_len = len;

        if (EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len) != 1) break;
        plaintext_len += len;

        success = true;
    } while (false);

    EVP_CIPHER_CTX_free(ctx);
    if (!success) return "";

    return std::string(reinterpret_cast<const char*>(plaintext.data()), plaintext_len);
}

bool Crypto::saveEncryptedFile(const std::string& filename,
                               const std::string& plainData,
                               const std::string& password)
{
    std::string encrypted = encrypt(plainData, password);
    if (encrypted.empty()) return false;

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;
    file.write(encrypted.data(), encrypted.size());
    file.close();
    return file.good();
}

bool Crypto::loadEncryptedFile(const std::string& filename,
                               std::string& plainData,
                               const std::string& password)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;

    std::ostringstream oss;
    oss << file.rdbuf();
    std::string encrypted = oss.str();
    file.close();

    plainData = decrypt(encrypted, password);
    return !plainData.empty();
}
