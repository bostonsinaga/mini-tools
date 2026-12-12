#ifndef __MINI_TOOLS__UTILS__SCANNER_TPP__
#define __MINI_TOOLS__UTILS__SCANNER_TPP__

namespace mini_tools {
namespace utils {

  /** Primitive Data Type Detectors */

  template <NUMBER T>
  PAIR2<T, bool> Scanner::stringToNumber(CR_STR str) {
    // select all available number conversion types
    try {
      if constexpr (std::is_same_v<T, int>) {
        return { std::stoi(str), false };
      }
      else if constexpr (std::is_same_v<T, long>) {
        return { std::stol(str), false };
      }
      else if constexpr (std::is_same_v<T, LLI>) {
        return { std::stoll(str), false };
      }
      else if constexpr (std::is_same_v<T, ULI>) {
        return { std::stoul(str), false };
      }
      else if constexpr (std::is_same_v<T, ULLI>) {
        return { std::stoull(str), false };
      }
      else if constexpr (std::is_same_v<T, float>) {
        return { std::stof(str), false };
      }
      else if constexpr (std::is_same_v<T, double>) {
        return { std::stod(str), false };
      }
      else if constexpr (std::is_same_v<T, LD>) {
        return { std::stold(str), false };
      }
      else return { std::stoi(str), false };
    }
    catch (...) {}

    /**
     * The 'str' is empty or 'str' does not contain numbers
     * or does not start with a number or decimal point.
     * The converted number created as default.
     */
    return { T(), true };
  }

  template <NUMBER T>
  VEC_STR Scanner::numbersToStrings(CR_VEC<T> numbers) {
    VEC_STR strings;
    for (CR<T> n : numbers) strings.push_back(std::to_string(n));
    return strings;
  }

  template <NUMBER T>
  VEC<T> Scanner::parseNumbers(CR_STR text) {

    VEC<T> numVec;
    std::string numStr;

    bool separated = false,
      hasDecimalPoint = false,
      skip = false;

    for (int i = 0; i < text.length(); i++) {

      if (separated && std::isdigit(text[i])) {
        separated = false;
      }

      if (!separated) {
        bool isDecimalPoint = numStr.length() > 0 && text[i] == '.';

        if (std::isdigit(text[i]) || (
          !hasDecimalPoint && isDecimalPoint
        )) {
          numStr += text[i];
          if (isDecimalPoint) hasDecimalPoint = true;

          if (i == text.length() - 1) skip = false;
          else skip = true;
        }
        else skip = false;

        if (!skip &&
          Scanner::isSeparator(text, i) &&
          numStr.length() > 0
        ) {
          numVec.push_back(Scanner::stringToNumber<T>(numStr).first);
          hasDecimalPoint = false;
          numStr = "";
        }
      }
    }

    return numVec;
  }

  template <STRING T>
  VEC<T> Scanner::parseWords(CR_STR text) {

    VEC<T> wordVec;
    bool separated = false;
    std::string chars;

    for (int i = 0; i < text.length(); i++) {

      if (separated && std::isalpha(text[i])) {
        separated = false;
      }

      if (!separated) {
        chars += text[i];

        if (Scanner::isSeparator(text, i)) {
          wordVec.push_back(chars);
          separated = true;
          chars = "";
        }
      }
    }

    return wordVec;
  }

  template <NUMBER T>
  VEC<T> Scanner::txtToNumbers(CR_FS_PATH path) {

    return Scanner::parseNumbers<T>(
      Scanner::readFileString(path)
    );
  }

  template <STRING T>
  VEC<T> Scanner::txtToWords(CR_FS_PATH path) {

    return Scanner::parseWords<T>(
      Scanner::readFileString(path)
    );
  }
}}

#endif // __MINI_TOOLS__UTILS__SCANNER_TPP__