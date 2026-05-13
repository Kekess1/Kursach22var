#pragma once
#include <string>

// Модуль шифрования / дешифрования на базе OpenSSL.
// Используется симметричный шифр AES-256 в режиме CBC.
// Ключ шифрования (256 бит) и вектор инициализации (128 бит) производятся из пароля
// функцией формирования ключа PBKDF2-HMAC-SHA256 со случайной 16-байтной солью.
//
// Формат зашифрованного файла:
//   [16 байт соли] [16 байт IV] [блоки шифротекста, кратные 16 байтам]
class Crypto {
public:
    // Зашифровать данные паролем.
    // Возвращает бинарную строку: соль + IV + шифротекст. При ошибке — пустую строку.
    static std::string encrypt(const std::string& plaintext, const std::string& password);

    // Расшифровать данные паролем (формат входа — как у encrypt).
    // При ошибке возвращает пустую строку.
    static std::string decrypt(const std::string& ciphertext, const std::string& password);

    // Сохранить зашифрованный файл
    static bool saveEncryptedFile(const std::string& filename,
                                  const std::string& plainData,
                                  const std::string& password);

    // Прочитать и расшифровать файл
    static bool loadEncryptedFile(const std::string& filename,
                                  std::string& plainData,
                                  const std::string& password);
};
