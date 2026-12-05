/******************************************************************************
* Enigma                                                                      *
*                                                                             *
* (C) Copyright 2026, Phil Underwood. All rights reserved.                    *
*                                                                             *
* This software is licensed under the terms of the 3-Clause BSD License       *
* which can be obtained from https://opensource.org/license/bsd-3-clause/.    *
******************************************************************************/

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

constexpr std::int64_t cSTART_CHAR = 0x20;
constexpr std::int64_t cNUM_CHARS = 95;

std::int64_t normaliseInput(std::int64_t value) {
  std::int64_t result = value % cNUM_CHARS;
  return result < 0 ? result + cNUM_CHARS : result;
}

std::uint64_t findCharPos1(std::int64_t index, std::int64_t mod = 0) {
  const std::int64_t a = normaliseInput(index);
  const std::int64_t b = normaliseInput(mod);
  return static_cast<std::uint64_t>((a + b) % cNUM_CHARS);
}

std::uint64_t findCharPos2(std::int64_t index, std::int64_t mod = 0) {
  const std::int64_t a = normaliseInput(index);
  const std::int64_t b = normaliseInput(mod);
  return static_cast<std::uint64_t>((a - b + cNUM_CHARS) % cNUM_CHARS);
}

std::int32_t main() {
  const std::int64_t paramStep_ = 0;
  const std::vector<std::int64_t> paramKeys_ = {123, 456, 789};
  const std::string paramFile_ = "Hello, I'd like to eat chips for dinner.";

  const std::size_t numberOfWheels_ = paramKeys_.size();
  const std::size_t fileSize_ = paramFile_.size();

  /// Define character set
  std::string charVec_(cNUM_CHARS, '\0');
  for (std::int64_t c = 0; c < cNUM_CHARS; ++c) {
    charVec_[c] = static_cast<std::int8_t>(c + cSTART_CHAR);
  }

  /// Setup wheels
  std::vector<std::uint32_t> wheelPositions1_;
  wheelPositions1_.resize(numberOfWheels_);
  for (std::uint32_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions1_[w] = findCharPos1(paramKeys_[w]);
  }

  /// Encrypt file
  std::string encryptedFile_(fileSize_, '\0');
  for (std::int64_t f = 0; f < static_cast<std::int64_t>(fileSize_); ++f) {
    std::uint64_t charPos = static_cast<std::uint64_t>(paramFile_[f] - cSTART_CHAR);
    for (std::int64_t w = 0; w < static_cast<std::int64_t>(numberOfWheels_); ++w) {
      // Calculate new wheel position
      wheelPositions1_[w] = findCharPos1(wheelPositions1_[w], paramStep_);
      // Find new character position
      charPos = findCharPos1(charPos, wheelPositions1_[w]);
    }
    encryptedFile_[f] = charVec_[charPos];
  }

  /// Setup wheels
  std::vector<std::uint32_t> wheelPositions2_(numberOfWheels_, 0);
  for (std::int64_t w = 0; w < static_cast<std::int64_t>(numberOfWheels_); ++w) {
    wheelPositions2_[w] = findCharPos1(paramKeys_[w]);
  }

  /// Decrypt file
  std::string decryptedFile(fileSize_, '\0');
  for (std::int64_t f = 0; f < static_cast<std::int64_t>(fileSize_); ++f) {
    std::uint64_t charPos = static_cast<std::uint64_t>(encryptedFile_[f] - cSTART_CHAR);
    // Reverse wheel order
    for (std::int64_t w = static_cast<std::int64_t>(numberOfWheels_) - 1; w >= 0; --w) {
      // Repeat operations
      wheelPositions2_[w] = findCharPos1(wheelPositions2_[w], paramStep_);
      // Subtract wheel shift
      charPos = findCharPos2(charPos, wheelPositions2_[w]);
    }
    decryptedFile[f] = charVec_[charPos];
  }

  std::cout << paramFile_ << std::endl;
  std::cout << encryptedFile_ << std::endl;
  std::cout << decryptedFile << std::endl;

  return 0;
}
