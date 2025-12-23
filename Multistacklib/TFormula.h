#pragma once
#include "..//Multistacklib/Stack.h"
#include "..//Multistacklib/TVector.h"
#include <cstring>
#include <string>
#include <cmath>
#include <stdexcept>

class TFormula {
private:
  TVector<char> Formula; // входная строка
  TVector<char> PostfixForm; // постфиксная запись
  TStack<int> bracketStack; // стек для проверки скобок
  TStack<char> operatorStack; // стек для перевода в постфиксную форму
  TStack<double> calcStack; // стек для вычисления

  int GetPriority(char op);
  bool IsOperator(char c);
  bool IsDigit(char c);
  bool IsBracket(char c);

public:
  TFormula(const char* form = nullptr);
  TFormula(const TFormula& other);
  TFormula(TFormula&& other);
  ~TFormula();

  void SetFormula(const char* form);
  std::string GetFormula() const;
  std::string GetPostfix() const;

  int FormulaChecker(TVector<int>& bracketPairs);

  int FormulaConverter();

  double FormulaCalculator();

  TFormula& operator=(const TFormula& other);
  TFormula& operator=(TFormula&& other);
};


TFormula::TFormula(const char* form) 
{
  if (form != nullptr) 
    SetFormula(form);
}

TFormula::TFormula(const TFormula& other)
  : Formula(other.Formula),
  PostfixForm(other.PostfixForm),
  bracketStack(other.bracketStack),
  operatorStack(other.operatorStack),
  calcStack(other.calcStack) 
{ }

TFormula::TFormula(TFormula&& other)
  : Formula(std::move(other.Formula)),
  PostfixForm(std::move(other.PostfixForm)),
  bracketStack(std::move(other.bracketStack)),
  operatorStack(std::move(other.operatorStack)),
  calcStack(std::move(other.calcStack)) 
{ }

TFormula::~TFormula() 
{ }

void TFormula::SetFormula(const char* form) 
{
  if (form == nullptr) 
  {
    Formula.SetLen(0);
    return;
  }

  int len = strlen(form);
  Formula.SetLen(len);
  for (int i = 0; i < len; i++) 
    Formula[i] = form[i];

  PostfixForm.SetLen(0);
}

std::string TFormula::GetFormula() const 
{
  std::string result;
  for (int i = 0; i < Formula.GetLen(); i++) 
    result.push_back(Formula[i]);

  return result;
}

std::string TFormula::GetPostfix() const 
{
  std::string result;
  for (int i = 0; i < PostfixForm.GetLen(); i++) 
    result.push_back(PostfixForm[i]);
  
  return result;
}

int TFormula::GetPriority(char op) 
{
  switch (op) 
  {
  case '(': return 0;
  case ')': return 1;
  case '+': return 2;
  case '-': return 2;
  case '*': return 3;
  case '/': return 3;
  default: return -1;
  }
}

bool TFormula::IsOperator(char c) 
{
  return c == '+' || c == '-' || c == '*' || c == '/';
}

bool TFormula::IsDigit(char c) 
{
  return (c >= '0' && c <= '9') || c == '.';
}

bool TFormula::IsBracket(char c)
{
  return c == '(' || c == ')';
}

int TFormula::FormulaChecker(TVector<int>& bracketPairs) 
{
  int errorCount = 0;
  int formulaLen = Formula.GetLen();

  // Устанавливаем размер массива для пар скобок
  bracketPairs.SetLen(formulaLen * 2); // Каждая позиция может быть началом или концом скобки

  // Инициализируем массив нулями
  for (int i = 0; i < bracketPairs.GetLen(); i++) 
    bracketPairs[i] = 0;

  int pairIndex = 0;

  // Просматриваем формулу слева направо
  for (int i = 0; i < formulaLen; i++) 
  {
    char c = Formula[i];

    if (c == '(') 
      // Открывающая скобка - помещаем ее номер в стек
      bracketStack.Put(i + 1); // +1 для 1-индексации

    else if (c == ')') 
    {
      // Закрывающая скобка
      if (!bracketStack.IsEmpty()) 
      {
        // Извлекаем соответствующую открывающую скобку
        int openBracketPos = bracketStack.Get();
        bracketPairs[pairIndex++] = openBracketPos;
        bracketPairs[pairIndex++] = i + 1; // +1 для 1-индексации
      }
      else 
      {
        // Лишняя закрывающая скобка
        bracketPairs[pairIndex++] = 0;
        bracketPairs[pairIndex++] = i + 1; // +1 для 1-индексации
        errorCount++;
      }
    }
  }

  // Проверяем оставшиеся открывающие скобки в стеке
  while (!bracketStack.IsEmpty()) 
  {
    int openBracketPos = bracketStack.Get();
    bracketPairs[pairIndex++] = openBracketPos;
    bracketPairs[pairIndex++] = 0;
    errorCount++;
  }

  // Обрезаем массив до фактического размера
  bracketPairs.SetLen(pairIndex);

  return errorCount;
}

int TFormula::FormulaConverter() 
{
  // Сначала проверяем скобки
  TVector<int> bracketPairs;
  int errorCount = FormulaChecker(bracketPairs);

  if (errorCount > 0) 
    return -1; 

  // Очищаем постфиксную форму
  PostfixForm.SetLen(0);

  int formulaLen = Formula.GetLen();
  bool lastWasDigit = false;

  for (int i = 0; i < formulaLen; i++) 
  {
    char c = Formula[i];

    if (IsDigit(c)) 
    {
      // Если это цифра или точка, добавляем в выходную строку
      if (lastWasDigit) 
        // Добавляем пробел только если предыдущий символ был не цифрой
        PostfixForm.push_back(c);

      else 
      {
        if (PostfixForm.GetLen() > 0 && PostfixForm[PostfixForm.GetLen() - 1] != ' ') 
          PostfixForm.push_back(' ');

        PostfixForm.push_back(c);
      }
      lastWasDigit = true;
    }
    else if (c == '(') 
    {
      // Открывающая скобка - помещаем в стек
      operatorStack.Put(c);
      lastWasDigit = false;
    }
    else if (c == ')') 
    {
      // Закрывающая скобка - выталкиваем операторы до открывающей скобки
      while (!operatorStack.IsEmpty() && operatorStack.GetMemory()[operatorStack.GetTop() - 1] != '(') 
      {
        char op = operatorStack.Get();
        PostfixForm.push_back(' ');
        PostfixForm.push_back(op);
      }

      // Удаляем открывающую скобку из стека
      if (!operatorStack.IsEmpty()) 
        operatorStack.Get(); // Удаляем '('

      lastWasDigit = false;
    }
    else if (IsOperator(c)) 
    {
      // Оператор
      if (PostfixForm.GetLen() > 0 && PostfixForm[PostfixForm.GetLen() - 1] != ' ') 
        PostfixForm.push_back(' ');

      lastWasDigit = false;

      int currentPriority = GetPriority(c);

      // Выталкиваем операторы с более высоким или равным приоритетом
      while (!operatorStack.IsEmpty())
      {
        char topOp = operatorStack.GetMemory()[operatorStack.GetTop() - 1];
        int topPriority = GetPriority(topOp);

        if (topPriority >= currentPriority && topOp != '(') 
        {
          char op = operatorStack.Get();
          PostfixForm.push_back(' ');
          PostfixForm.push_back(op);
        }
        else 
          break;
      }

      // Помещаем текущий оператор в стек
      operatorStack.Put(c);
    }
    else if (c == ' ') 
      // Пропускаем пробелы
      continue;

    else 
      // Недопустимый символ
      return -1;
  }

  // Выталкиваем оставшиеся операторы из стека
  while (!operatorStack.IsEmpty()) 
  {
    char op = operatorStack.Get();
    PostfixForm.push_back(' ');
    PostfixForm.push_back(op);
  }

  return 0; 
}

double TFormula::FormulaCalculator() 
{
  // Сначала конвертируем в постфиксную форму
  if (FormulaConverter() != 0) 
    throw std::runtime_error("Ошибка в формуле");

  // Очищаем стек вычислений
  while (!calcStack.IsEmpty()) 
    calcStack.Get();

  int postfixLen = PostfixForm.GetLen();
  char* buffer = new char[postfixLen + 1];

  // Копируем постфиксную форму в буфер для обработки
  for (int i = 0; i < postfixLen; i++) 
    buffer[i] = PostfixForm[i];

  buffer[postfixLen] = '\0';

  // Используем strtok для разбиения на токены
  char* token = strtok(buffer, " ");

  while (token != nullptr) 
  {
    if (strlen(token) == 1 && IsOperator(token[0])) 
    {
      if (calcStack.GetTop() < 2) 
      {
        delete[] buffer;
        throw std::runtime_error("Недостаточно операндов для операции");
      }

      double operand2 = calcStack.Get();
      double operand1 = calcStack.Get();
      double result;

      switch (token[0]) 
      {
      case '+':
        result = operand1 + operand2;
        break;
      case '-':
        result = operand1 - operand2;
        break;
      case '*':
        result = operand1 * operand2;
        break;
      case '/':
        if (operand2 == 0) 
        {
          delete[] buffer;
          throw std::runtime_error("Деление на ноль");
        }
        result = operand1 / operand2;
        break;
      default:
        delete[] buffer;
        throw std::runtime_error("Неизвестная операция");
      }

      calcStack.Put(result);
    }
    else 
    {
      // Пытаемся преобразовать в число
      char* endptr;
      double value = strtod(token, &endptr);

      if (*endptr != '\0') 
      {
        delete[] buffer;
        throw std::runtime_error("Нечисловой операнд");
      }

      calcStack.Put(value);
    }

    token = strtok(nullptr, " ");
  }

  delete[] buffer;

  if (calcStack.GetTop() != 1) 
    throw std::runtime_error("Ошибка в вычислениях");

  return calcStack.Get();
}

TFormula& TFormula::operator=(const TFormula& other) 
{
  if (this != &other) 
  {
    Formula = other.Formula;
    PostfixForm = other.PostfixForm;
    bracketStack = other.bracketStack;
    operatorStack = other.operatorStack;
    calcStack = other.calcStack;
  }
  return *this;
}

TFormula& TFormula::operator=(TFormula&& other) 
{
  if (this != &other) 
  {
    Formula = std::move(other.Formula);
    PostfixForm = std::move(other.PostfixForm);
    bracketStack = std::move(other.bracketStack);
    operatorStack = std::move(other.operatorStack);
    calcStack = std::move(other.calcStack);
  }
  return *this;
}