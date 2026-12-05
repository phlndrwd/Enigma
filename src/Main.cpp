#include <cstdint>
#include <iostream>
#include <vector>

const std::uint32_t cSTART_CHAR = 0x20;
const std::uint32_t cNUM_CHARS = 95;

std::uint64_t findCharPos1(std::int64_t index, std::int64_t mod = 0) {
  return static_cast<std::uint64_t>((index + mod) % cNUM_CHARS);
}

std::uint64_t findCharPos2(std::int64_t index, std::int64_t mod = 0) {
   std::int64_t pos = (index - mod) % cNUM_CHARS;
   if(pos < 0)
     pos += cNUM_CHARS;
   return static_cast<std::uint64_t>(pos);
}

std::int32_t main(std::int32_t argc, char* argv[]) {
  const std::int32_t paramStep_ = 2;
  const std::vector<std::int32_t> paramKeys_ = {123, 456, 789};
  const std::string paramFile_ = "Hello, I'd like to eat chips for dinner.";

  const std::uint32_t numberOfWheels_ = paramKeys_.size();
  const std::uint64_t fileSize_ = paramFile_.size();

  /// Define character set
  std::string charVec_;
  charVec_.resize(cNUM_CHARS);
  for (std::int32_t c = 0; c < static_cast<std::int32_t>(cNUM_CHARS); ++c) {
    charVec_[c] = static_cast<std::int8_t>(c + cSTART_CHAR);
  }

  /// Setup wheels
  std::vector<std::uint32_t> wheelPositions1_;
  wheelPositions1_.resize(numberOfWheels_);
  for(std::uint32_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions1_[w] = findCharPos1(paramKeys_[w]);
  }

  /// Encrypt file
  std::string encryptedFile_;
  encryptedFile_.resize(fileSize_);
  for(std::uint32_t f = 0; f < fileSize_; ++f) {
    std::uint8_t fileChar = paramFile_[f];
    std::uint64_t charPos = charVec_.find(fileChar);
    for(std::uint32_t w = 0; w < numberOfWheels_; ++w) {
      // Calculate new wheel position = starting postion + step
      wheelPositions1_[w] = findCharPos1(wheelPositions1_[w], paramStep_);
      // Find new character position
      charPos = findCharPos1(charPos, wheelPositions1_[w]);
    }
    encryptedFile_[f] = charVec_[charPos];
  }

  /// Setup wheels
  std::vector<std::uint32_t> wheelPositions2_;
  wheelPositions2_.resize(numberOfWheels_);
  std::uint32_t stepTotal = fileSize_ * paramStep_;
  for(std::uint32_t w = 0; w < numberOfWheels_; ++w) {
    wheelPositions2_[w] = findCharPos1(paramKeys_[w], stepTotal);
  }

  /// Decrypt file
  std::string decryptedFile;
  decryptedFile.resize(fileSize_);
  for(std::int32_t f = static_cast<std::uint32_t>(fileSize_ - 1); f > -1; --f) {
    std::uint8_t fileChar = encryptedFile_[f];
    std::uint64_t charPos = charVec_.find(fileChar);
    for(std::int32_t w = static_cast<std::int32_t>(numberOfWheels_ - 1); w > -1; --w) {
      // Find new character position
      charPos = findCharPos2(charPos, wheelPositions2_[w]);
      // Calculate new wheel position = starting postion + step
      wheelPositions2_[w] = findCharPos2(wheelPositions2_[w], paramStep_);
    }
    decryptedFile[f] = charVec_[charPos];
  }

  std::cout << paramFile_ << std::endl;
  std::cout << encryptedFile_ << std::endl;
  std::cout << decryptedFile << std::endl;
  return 0;
}
