#include <iostream>
#include <map>

#include "FileHandler.hpp"

int main()
{
  std::string filePath = "input.txt";

  FileHandler file(filePath);
  std::string program;

  if (file.IsOpen())
  {
    // The program from the puzzle input file
    file.GetLine(program);
  }

  // The repeating pattern of waypoints
  const std::string pattern = "roygbv";

  // Create mapping from colors to positions (0-5)
  std::map<char, int> color_positions;
  for (int i = 0; i < pattern.length(); i++)
  {
    color_positions[pattern[i]] = i;
  }

  // Start at red waypoint (position 0)
  int current_position = 0;
  long long total_distance = 0;

  // Process each instruction in the program
  for (char instruction : program)
  {
    int target_color_pos = color_positions[instruction];

    // Find next occurrence of this color after current position
    int next_occurrence;

    if (target_color_pos > current_position)
    {
      // Next occurrence is ahead in the same cycle
      next_occurrence = target_color_pos;
    }
    else
    {
      // Next occurrence wraps around to the start of the cycle
      next_occurrence = pattern.length() + target_color_pos;
    }

    // Calculate distance (number of positions we move through)
    int distance = next_occurrence - current_position;

    total_distance += distance;
    current_position = next_occurrence % pattern.length(); // Wrap around for next iteration
  }

  std::cout << "Total distance: " << total_distance << std::endl;

  return 0;
}
