/*
    Simple XOR Encryption
    XOR is reversible because:
        (value ^ key) ^ key == value

    Integral values are handled by a constrained function template.
    Text is handled by XORing each byte with the same key.

    Encrypted text is displayed as numeric byte values because the resulting
    characters may not be printable.

    Requires C++20.
*/

#include <concepts>
#include <iostream>
#include <string>
#include <string_view>

template <std::integral T>
constexpr T xorEncrypt(T value, T key) noexcept {
    return static_cast<T>(value ^ key);
}

std::string xorEncrypt(std::string_view text, unsigned char key) {
    std::string result{text};

    for (char& character : result) {
        const auto byte{static_cast<unsigned char>(character)};
        character = static_cast<char>(byte ^ key);
    }

    return result;
}

int main() {
    constexpr int number{42};
    constexpr int numberKey{123};

    constexpr int encryptedNumber{xorEncrypt(number, numberKey)};
    constexpr int decryptedNumber{
        xorEncrypt(encryptedNumber, numberKey)
    };

    std::cout << "Integer example\n"
              << "Original:  " << number << '\n'
              << "Encrypted: " << encryptedNumber << '\n'
              << "Decrypted: " << decryptedNumber << "\n\n";

    constexpr unsigned char character{'A'};
    constexpr unsigned char characterKey{'K'};

    constexpr unsigned char encryptedCharacter{
        xorEncrypt(character, characterKey)
    };

    constexpr unsigned char decryptedCharacter{
        xorEncrypt(encryptedCharacter, characterKey)
    };

    std::cout << "Character example\n"
              << "Original:  " << static_cast<char>(character) << '\n'
              << "Encrypted byte: "
              << static_cast<unsigned int>(encryptedCharacter) << '\n'
              << "Decrypted: "
              << static_cast<char>(decryptedCharacter) << "\n\n";

    const std::string message{"Hello World"};

    const std::string encryptedMessage{
        xorEncrypt(message, characterKey)
    };

    const std::string decryptedMessage{
        xorEncrypt(encryptedMessage, characterKey)
    };

    std::cout << "String example\n"
              << "Original:  " << message << '\n'
              << "Encrypted bytes: ";

    for (const unsigned char byte : encryptedMessage) {
        std::cout << static_cast<unsigned int>(byte) << ' ';
    }

    std::cout << "\nDecrypted: " << decryptedMessage << '\n';

    return 0;
}
