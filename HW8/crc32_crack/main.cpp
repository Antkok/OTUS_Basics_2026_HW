#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
#include <thread>

#include "CRC32.hpp"
#include "IO.hpp"

/// @brief Переписывает последние 4 байта значением value
void replaceLastFourBytes(std::vector<char> &data, uint32_t value) {
  std::copy_n(reinterpret_cast<const char *>(&value), 4, data.end() - 4);
}

/**
 * @brief Формирует новый вектор с тем же CRC32, добавляя в конец оригинального
 * строку injection и дополнительные 4 байта
 * @details При формировании нового вектора последние 4 байта не несут полезной
 * нагрузки и подбираются таким образом, чтобы CRC32 нового и оригинального
 * вектора совпадали
 * @param original оригинальный вектор
 * @param injection произвольная строка, которая будет добавлена после данных
 * оригинального вектора
 * @return новый вектор
 */
std::vector<char> hack(const std::vector<char> &original,
                       const std::string &injection) {
  const uint32_t originalCrc32 = crc32(original.data(), original.size());

  std::vector<char> result(original.size() + injection.size() + 4);
  auto it = std::copy(original.begin(), original.end(), result.begin());
  std::copy(injection.begin(), injection.end(), it);

  /*
   * Внимание: код ниже крайне не оптимален.
   * В качестве доп. задания устраните избыточные вычисления
   */
  const size_t maxVal = std::numeric_limits<uint32_t>::max();
//   for (size_t i = 0; i < maxVal; ++i) {
//     // Заменяем последние четыре байта на значение i
//     replaceLastFourBytes(result, uint32_t(i));
//     // Вычисляем CRC32 текущего вектора result
//     auto currentCrc32 = crc32(result.data(), result.size());

//     if (currentCrc32 == originalCrc32) {
//       std::cout << "Success\n";
//       return result;
//     }
//     // Отображаем прогресс
//     if (i % 1000 == 0) {
//       std::cout << "progress: "
//                 << static_cast<double>(i) / static_cast<double>(maxVal)
//                 << std::endl;
//     }
//   }
//   throw std::logic_error("Can't hack");
// }

  // Для доп. задания 1 - считаем неизменную часть сразу
  const size_t prefixSize = original.size() + injection.size();
  const uint32_t prefixCrc32 = crc32(result.data(), prefixSize);
  const uint32_t prefixPrev = ~prefixCrc32;

  unsigned threadCount = std::thread::hardware_concurrency();
  if (threadCount == 0) threadCount = 1;
  std::cout << "!!!! threadCount = "<< threadCount << "\n";

  // Разбиваем на threadCount поддиапазонов
  const size_t rangeSize = maxVal;
  const size_t chunkSize = (rangeSize + threadCount - 1) / threadCount; // чтобы не потерять при неровном делении

  // Пишем в разные индексы вектора
  std::vector<uint32_t> foundValue(threadCount, 0);
  std::vector<char>     foundFlag(threadCount, 0);
  std::vector<std::thread> threads;
  threads.reserve(threadCount);

  for (unsigned t = 0; t < threadCount; ++t) {
    const size_t begin = size_t(t) * chunkSize;
    const size_t end   = std::min(begin + chunkSize, rangeSize);
    if (begin >= end) continue;

    threads.emplace_back([&, t, begin, end]() {
      // До, доп задания 1
      // // Локальная копия — потоки не трогают общий result
      // std::vector<char> localResult = result;
      // for (size_t i = begin; i < end; ++i) {
      //   // Заменяем последние четыре байта на значение i
      //   replaceLastFourBytes(localResult, uint32_t(i));
      //   // Вычисляем CRC32 текущего вектора localResult
      //   auto currentCrc32 = crc32(localResult.data(), localResult.size());

      // После доп задания 1
      // Буфер tail только под 4 байта
      char tail[4];
      for (size_t i = begin; i < end; ++i) {

        std::copy_n(reinterpret_cast<const char *>(&i), 4, tail);
        // Считаем CRC только 4 байт, НО! надо не забыть про CRC неизменной части, при этом инвертируем её
        auto currentCrc32 = crc32(tail, 4, prefixPrev);

        if (currentCrc32 == originalCrc32) {
          foundValue[t] = uint32_t(i);
          foundFlag[t]  = 1;
          return;
        }
      }
    });
  }

  for (auto &th : threads) {
    th.join();
  }

  for (unsigned t = 0; t < threadCount; ++t) {
    if (foundFlag[t]) {
      replaceLastFourBytes(result, foundValue[t]);
      std::cout << "Success\n";
      return result;
    }
  }
  throw std::logic_error("Can't hack");
}

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Call with two args: " << argv[0]
              << " <input file> <output file>\n";
    return 1;
  }

  try {
    const std::vector<char> data = readFromFile(argv[1]);
    const std::vector<char> badData = hack(data, "He-he-he");
    writeToFile(argv[2], badData);
  } catch (std::exception &ex) {
    std::cerr << ex.what() << '\n';
    return 2;
  }
  return 0;
}
