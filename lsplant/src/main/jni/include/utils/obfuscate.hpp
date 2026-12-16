#pragma once
// [ScllQk] Compile-time string obfuscation (ported from zycore-obf / v1.11.0 B-line).
// Plaintext lives only in the type system (Cs...); .rodata holds ciphertext.
// Runtime decrypt XORs back with volatile reads (no constant-fold to plaintext).
// Decrypted value is byte-identical to the original string: hook behavior unchanged.
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

namespace lsplant::obf {
template <size_t N>
constexpr uint8_t obf_key(size_t i) {
    return static_cast<uint8_t>((0x5Au + N * 3u + i * 7u) & 0xFFu);
}
template <size_t N, char... Cs>
struct Cipher {
    // arr sized by the actual pack length: operator""_sym appends a trailing '\0',
    // so sizeof...(Cs) can be N+1. Never write more bytes than the array holds.
    static constexpr std::array<char, sizeof...(Cs)> value() {
        std::array<char, sizeof...(Cs)> arr{};
        size_t i = 0;
        ((arr[i] = static_cast<char>(static_cast<uint8_t>(Cs) ^ obf_key<N>(i)), ++i), ...);
        return arr;
    }
};
// Runtime decrypt to a process-lifetime static string.
template <size_t N, char... Cs>
[[gnu::noinline]] inline const std::string &decrypt() {
    static const std::string s = []() [[gnu::noinline]] {
        constexpr auto cipher = Cipher<N, Cs...>::value();
        std::string str(N, '\0');
        for (size_t i = 0; i < N; ++i) {
            volatile uint8_t c = static_cast<uint8_t>(cipher[i]);
            str[i] = static_cast<char>(c ^ obf_key<N>(i));
        }
        return str;
    }();
    return s;
}
}  // namespace lsplant::obf
