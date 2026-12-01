#include <iostream>
#include <vector>

#include "FileHandler.hpp"
#include "Matrix.hpp"

int main(int argc, char const* argv[])
{
  std::string filePath = "input.txt";

  FileHandler file(filePath);

  std::vector<uint32_t> numbers;

  if (file.IsOpen())
  {
    // Read the file
    std::string line;
    while (file.GetLine(line))
    {
      uint number = std::stoull(line);
      if (number > numbers.size())
      {
        numbers.resize(number + 1, UINT32_MAX);
      }
      if (numbers[number] == UINT32_MAX)
      {
        numbers[number] = 0;
      }
      numbers[number]++;
    }
  }

  uint index1 = UINT32_MAX;
  uint index2 = UINT32_MAX;
  uint index3 = UINT32_MAX;
  for (int i = 1; i <= 3; ++i)
  {
    uint maxIndex = 0;
    for (int n = 1; n < numbers.size(); ++n)
    {
      if (numbers[n] < numbers[maxIndex] && index1 != n && index2 != n && index3 != n)
      {
        maxIndex = n;
      }
    }

    if (index1 == UINT32_MAX)
      index1 = maxIndex;
    else if (index2 == UINT32_MAX)
      index2 = maxIndex;
    else if (index3 == UINT32_MAX)
      index3 = maxIndex;
    std::cout << index1 << " " << index2 << " " << index3 << std::endl;
  }

  std::cout << "Res: " << (index1 * index2 * index3) << std::endl;
  return 0;
}
