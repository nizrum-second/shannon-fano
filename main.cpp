#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <locale>

// Структура для узла символа, содержащая символ, его частоту и код
struct SymbolNode
{
  wchar_t symbol;   // Символ
  int frequency;    // Частота появления символа
  std::wstring code; // Код символа, присвоенный в процессе кодирования
};

// Функция для сравнения двух символов по убыванию их частоты
bool compareSymbols(const SymbolNode &a, const SymbolNode &b)
{
  return a.frequency > b.frequency; // Сравниваем частоты
}

// Рекурсивная функция для присвоения кодов символам по методу Шеннона-Фано
void assignCodes(std::vector<SymbolNode> &symbols, int start, int end, const std::wstring &code)
{
  // Если начальный и конечный индексы совпадают, присваиваем код
  if (start == end)
  {
    symbols[start].code = code; // Присваиваем код символу
    return;
  }

  // Подсчет общей частоты символов в текущем диапазоне
  int total = 0;
  for (int i = start; i <= end; ++i)
    total += symbols[i].frequency; // Суммируем частоты

  // Разделение символов на две группы
  int sum = 0; // Сумма частот для первой группы
  int split = start; // Индекс для разделения
  for (int i = start; i <= end; ++i)
  {
    sum += symbols[i].frequency; // Добавляем частоту текущего символа
    // Если сумма первой группы достигает или превышает половину общей частоты
    if (sum * 2 >= total)
    {
      split = i; // Устанавливаем индекс разделения
      break; // Выходим из цикла
    }
  }

  // Рекурсивно присваиваем коды для обеих групп
  assignCodes(symbols, start, split, code + L"0"); // Для первой группы добавляем '0'
  assignCodes(symbols, split + 1, end, code + L"1"); // Для второй группы добавляем '1'
}

int main()
{
  std::locale::global(std::locale("ru_RU.UTF-8"));
  std::wcout.imbue(std::locale());

  // Исходный текст для кодирования
  std::wstring text = L"Перводан, другодан, На колоде барабан; Свистель, коростель, Пятерка, шестерка, утюг.";
  std::map<wchar_t, int> frequencyMap; // Карта для хранения частоты символов

  // Подсчет частоты каждого символа в тексте
  for (wchar_t c : text)
  {
    frequencyMap[c]++; // Увеличиваем счетчик для символа
  }

  // Вывод символов и их частоты
  for (const auto &elem : frequencyMap)
  {
    std::wcout << L"Символ: " << elem.first << L" Количество: " << elem.second << "\n"; // Выводим символ и его частоту
  }

  // Создание вектора символов из карты частот
  std::vector<SymbolNode> symbols;
  for (const auto &[symbol, freq] : frequencyMap)
  {
    symbols.push_back({symbol, freq, L""}); // Добавляем символы в вектор
  }

  // Сортировка символов по убыванию частоты
  std::sort(symbols.begin(), symbols.end(), compareSymbols);
  // Присвоение кодов символам
  assignCodes(symbols, 0, symbols.size() - 1, L"");

  // Вывод символов и их кодов
  std::cout << "\nСимволы и их коды по методу Шеннона-Фано:\n";
  for (const auto &symbol : symbols)
  {
    std::wcout << symbol.symbol << L": " << symbol.code << "\n"; // Выводим символ и его код
  }

  // Кодирование исходной строки
  std::cout << "\nЗакодированная строка:\n";
  for (char c : text)
  {
    // Поиск символа в векторе и вывод его кода
    auto it = std::find_if(symbols.begin(), symbols.end(), [&](const SymbolNode &s)
                           { return s.symbol == c; }); // Находим символ
    if (it != symbols.end())
    {
      std::wcout << it->code; // Выводим код символа
    }
  }
  std::cout << std::endl; // Завершаем вывод

  return 0; // Завершение программы
}