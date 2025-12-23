#include <iostream>
#include <string>
#include "..//build/Multistacklib/TFormula.h"

int main() {
  std::string expression;

  std::getline(std::cin, expression);

  try
  {
    TFormula formula(expression.c_str());
    double result = formula.FormulaCalculator();
   // std::cout << formula.GetPostfix() << std::endl;
    std::cout << result << std::endl;


  }
  catch (const std::exception& e) 
  {
    std::cout << "Ошибка: " << e.what() << std::endl;
    return 1;
  }

  return 0;
  
}