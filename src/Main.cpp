/******************************************************************************
* Enigma                                                                      *
*                                                                             *
* (C) Copyright 2026, Phil Underwood. All rights reserved.                    *
*                                                                             *
* This software is licensed under the terms of the 3-Clause BSD License       *
* which can be obtained from https://opensource.org/license/bsd-3-clause/.    *
******************************************************************************/

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

constexpr std::size_t cSTART_CHAR = 0;
constexpr std::size_t cNUM_CHARS = 128;
constexpr std::int64_t cNUM_CHARS_SIGNED = static_cast<std::int64_t>(cNUM_CHARS);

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

int main() {
  const std::int64_t paramStep_ = 1;
  const std::vector<std::int64_t> paramKeys_ = {123, 456, 789};
  const std::string paramFile_ = "Hello, I'd like to eat chips for dinner.";

  const std::size_t numberOfWheels_ = paramKeys_.size();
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
    wheelPositions1_[w] = normaliseInput(paramKeys_[w]);
  }

  /// Encrypt file
  std::string encryptedFile_(fileSize_, '\0');
  for (std::size_t f = 0; f < fileSize_; ++f) {
    std::size_t charPos = inputPositions[f];
    for (std::size_t w = 0; w < numberOfWheels_; ++w) {
      std::uint64_t step = paramStep_ * ((f * numberOfWheels_) + w);
      wheelPositions1_[w] = findCharPos1(wheelPositions1_[w], step);
      charPos = findCharPos1(charPos, static_cast<std::int64_t>(wheelPositions1_[w]));
    }
    encryptedFile_[f] = charVec_[charPos];
  }

  /// Setup wheels
  std::vector<std::size_t> wheelPositions2_(numberOfWheels_);
  for (std::size_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions2_[w] = normaliseInput(paramKeys_[w]);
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
      std::uint64_t step = paramStep_ * ((f * numberOfWheels_) + w);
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
