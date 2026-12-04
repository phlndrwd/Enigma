#include <cstdint>
#include <iostream>
#include <vector>

std::int32_t main(std::int32_t argc, char* argv[]) {

  const std::uint32_t cSTART_CHAR = 0x20;
  const std::uint32_t cNUM_CHARS = 95;

  const std::uint32_t paramStep = 1;
  const std::vector<std::int32_t> paramKeys_ = {123, 456, 789};
  const std::string paramFile = "Hello, I'd like to eat chips for dinner.";

  const std::uint32_t numberOfWheels_ = paramKeys_.size();
  const std::uint64_t fileSize_ = paramFile.size();

  /// Define character set
  std::string charVec_;
  charVec_.resize(cNUM_CHARS);
  for (std::int32_t c = 0; c < static_cast<std::int32_t>(cNUM_CHARS); ++c) {
    charVec_[c] = static_cast<std::int8_t>(c + cSTART_CHAR);
  }
  /// Setup wheels
  std::vector<std::string> wheels_;
  wheels_.resize(numberOfWheels_);
  for(std::int32_t i = 0; i < static_cast<std::int32_t>(numberOfWheels_); ++i) {
    wheels_[i].resize(cNUM_CHARS);
    std::int32_t key = paramKeys_[i];
    for (std::int32_t c = 0; c < static_cast<std::int32_t>(cNUM_CHARS); ++c) {
      std::int32_t cmod = (c + key) % cNUM_CHARS;
      wheels_[i][c] = charVec_[cmod];
    }
  }
  /// Encrypt file
  std::string encryptedFile;
  encryptedFile.resize(fileSize_);
  std::uint32_t stepSum = 0;
  for(std::int32_t f = 0; f < static_cast<std::int32_t>(fileSize_); ++f) {
    std::uint8_t fileChar = paramFile[f];
    std::uint64_t pos = charVec_.find(fileChar);

    for(std::int32_t i = 0; i < static_cast<std::int32_t>(numberOfWheels_); ++i) {
      if(pos != std::string::npos) {
        fileChar = wheels_[i][pos];
      }
      stepSum += paramStep;
      pos = wheels_[i].find(fileChar);
      pos = (pos + stepSum) % cNUM_CHARS;
    }
    encryptedFile[f] = fileChar;
  }
  /// Decrypt file
  std::string decryptedFile;
  decryptedFile.resize(fileSize_);
  std::int32_t stepTotal = fileSize_ * numberOfWheels_ * paramStep;
  for(std::int32_t f = 0; f < static_cast<std::int32_t>(fileSize_); ++f) {
    std::uint8_t encryptedChar = encryptedFile[f];
    std::uint64_t pos = wheels_[numberOfWheels_ - 1].find(encryptedChar);
    for(std::int32_t i = static_cast<std::int32_t>(numberOfWheels_ - 1); i > -1; --i) {
      if(pos != std::string::npos) {
        encryptedChar = wheels_[i][pos];
      }
      pos = wheels_[i].find(encryptedChar);
      pos = (pos - stepTotal) % cNUM_CHARS;
      stepTotal -= paramStep;
    }
    decryptedFile[f] = charVec_[pos];
  }

  std::cout << paramFile << std::endl;
  std::cout << encryptedFile << std::endl;
  std::cout << decryptedFile << std::endl;
  return 0;
}
