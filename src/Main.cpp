/******************************************************************************
* Enigma                                                                      *
*                                                                             *
* (C) Copyright 2026, Phil Underwood. All rights reserved.                    *
*                                                                             *
* This software is licensed under the terms of the 3-Clause BSD License       *
* which can be obtained from https://opensource.org/license/bsd-3-clause/.    *
******************************************************************************/

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

constexpr std::size_t cSTART_CHAR = 0;
constexpr std::size_t cNUM_CHARS = 128;
constexpr std::int64_t cNUM_CHARS_SIGNED = static_cast<std::int64_t>(cNUM_CHARS);

struct Options {
  bool decrypt = false;            // Encryption is the default.
  std::int32_t step = 1;
  std::vector<std::int32_t> keys;
  std::string file;
  std::string text;
  bool hasFile = false;
  bool hasText = false;
};

void printUsage(const char* program) {
  std::cerr
      << "Usage: " << program
      << " [-e | -d] [-s STEP] -k INTEGER [INTEGER ...] (-f PATH | -t TEXT)\n"
      << "\nOptions:\n"
      << "  -e              Encrypt (default)\n"
      << "  -d              Decrypt\n"
      << "  -s STEP         Set the step integer (default: 1)\n"
      << "  -k INTEGERS     Provide one or more integers\n"
      << "  -f PATH         Read input from a file\n"
      << "  -t TEXT         Use text provided on the command line\n";
}

bool parseInt32(std::string_view s, std::int32_t& value) {
  if (s.empty()) return false;

  const char* begin = s.data();
  const char* end = begin + s.size();
  const auto result = std::from_chars(begin, end, value);

  return result.ec == std::errc{} && result.ptr == end;
}

bool isOption(std::string_view arg) {
  // Treat negative integers such as "-2" as values, not options.
  std::int32_t ignored;
  return arg.size() > 1 && arg[0] == '-' && !parseInt32(arg, ignored);
}

bool parseArgs(int argc, char* argv[], Options& options) {
  bool hasKeys = false;
  bool hasStep = false;
  bool hasMode = false;

  for (int i = 1; i < argc; ++i) {
    const std::string_view arg = argv[i];

    if (arg == "-e" || arg == "-d") {
      if (hasMode) return false;
      hasMode = true;
      options.decrypt = (arg == "-d");
    } else if (arg == "-s") {
      if (hasStep || i + 1 >= argc) return false;
      hasStep = true;

      if (!parseInt32(argv[++i], options.step)) return false;
    } else if (arg == "-k") {
      if (hasKeys) return false;
      hasKeys = true;

      while (i + 1 < argc && !isOption(argv[i + 1])) {
        std::int32_t value;
        if (!parseInt32(argv[i + 1], value)) return false;

        options.keys.push_back(value);
        ++i;
      }

      if (options.keys.empty()) return false;
    } else if (arg == "-f" || arg == "-t") {
      if (options.hasFile || options.hasText || i + 1 >= argc) return false;
      if (isOption(argv[i + 1])) return false;

      if (arg == "-f") {
        options.file = argv[++i];
        options.hasFile = true;
      } else {
        options.text = argv[++i];
        options.hasText = true;
      }
    } else {
      return false;
    }
  }

  return hasKeys && (options.hasFile || options.hasText);
}

std::size_t normaliseInput(std::int64_t value) {
  std::int64_t result = value % cNUM_CHARS_SIGNED;
  if (result < 0) {
    result += cNUM_CHARS_SIGNED;
  }
  return static_cast<std::size_t>(result);
}

std::size_t findCharPos1(std::size_t index, std::int64_t mod = 0) {
  const std::size_t a = index % cNUM_CHARS;
  const std::size_t b = normaliseInput(mod);
  return (a + b) % cNUM_CHARS;
}

std::size_t findCharPos2(std::size_t index, std::int64_t mod = 0) {
  const std::size_t a = index % cNUM_CHARS;
  const std::size_t b = normaliseInput(mod);
  return (a + cNUM_CHARS - b) % cNUM_CHARS;
}

std::int32_t main(std::int32_t argc, char* argv[]) {
  Options options;

  if (!parseArgs(argc, argv, options)) {
    printUsage(argv[0]);
    return 1;
  }

  // Use options.decrypt, options.step, options.keys,
  // and either options.file or options.text here.

  const std::string paramFile_ = "Hello, I'd like to eat chips for dinner.";

  const std::size_t numberOfWheels_ = options.keys.size();
  const std::size_t fileSize_ = paramFile_.size();

  /// Define character set
  std::string charVec_(cNUM_CHARS, '\0');
  for (std::size_t c = 0; c < cNUM_CHARS; ++c) {
    charVec_[c] = static_cast<char>(c + cSTART_CHAR);
  }

  /// Convert input characters to positions
  std::vector<std::size_t> inputPositions(fileSize_);
  for (std::size_t f = 0; f < fileSize_; ++f) {
    const auto ch = static_cast<std::uint8_t>(paramFile_[f]);
    if (ch < cSTART_CHAR || ch >= cSTART_CHAR + cNUM_CHARS) {
      std::cerr << "Input contains a character outside the supported range\n";
      return 1;
    }
    inputPositions[f] = static_cast<std::size_t>(ch) - cSTART_CHAR;
  }

  /// Setup wheels
  std::vector<std::size_t> wheelPositions1_(numberOfWheels_);
  for (std::size_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions1_[w] = normaliseInput(options.keys[w]);
  }

  /// Encrypt file
  std::string encryptedFile_(fileSize_, '\0');
  for (std::size_t f = 0; f < fileSize_; ++f) {
    std::size_t charPos = inputPositions[f];
    for (std::size_t w = 0; w < numberOfWheels_; ++w) {
      std::uint64_t step = options.step * ((f * numberOfWheels_) + w);
      wheelPositions1_[w] = findCharPos1(wheelPositions1_[w], step);
      charPos = findCharPos1(charPos, static_cast<std::int64_t>(wheelPositions1_[w]));
    }
    encryptedFile_[f] = charVec_[charPos];
  }

  /// Setup wheels
  std::vector<std::size_t> wheelPositions2_(numberOfWheels_);
  for (std::size_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions2_[w] = normaliseInput(options.keys[w]);
  }

  /// Decrypt file
  std::string decryptedFile(fileSize_, '\0');
  for (std::size_t f = 0; f < fileSize_; ++f) {
    const auto ch = static_cast<std::uint8_t>(encryptedFile_[f]);
    if (ch < cSTART_CHAR || ch >= cSTART_CHAR + cNUM_CHARS) {
      std::cerr << "Encrypted data contains a character outside the supported range\n";
      return 1;
    }

    std::size_t charPos = static_cast<std::size_t>(ch) - cSTART_CHAR;
    for (std::size_t w = numberOfWheels_; w-- > 0;) {
      std::uint64_t step = options.step * ((f * numberOfWheels_) + w);
      wheelPositions2_[w] = findCharPos1(wheelPositions2_[w], step);
      charPos = findCharPos2(charPos, static_cast<std::int64_t>(wheelPositions2_[w]));
    }
    decryptedFile[f] = charVec_[charPos];
  }

  std::cout << paramFile_ << '\n';
  std::cout << encryptedFile_ << '\n';
  std::cout << decryptedFile << '\n';

  return 0;
}
