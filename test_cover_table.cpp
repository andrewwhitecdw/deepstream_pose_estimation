#include "cover_table.hpp"
#include <stdexcept>
#include <iostream>

int main()
{
  try
  {
    CoverTable t(-1, 5);
    std::cerr << "Expected exception for negative nrows\n";
    return 1;
  }
  catch (const std::invalid_argument&)
  {
  }

  try
  {
    CoverTable t(5, -1);
    std::cerr << "Expected exception for negative ncols\n";
    return 1;
  }
  catch (const std::invalid_argument&)
  {
  }

  CoverTable t(2, 3);
