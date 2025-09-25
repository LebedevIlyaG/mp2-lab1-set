#include "tset.h"

// Fake variables used as placeholders in tests
static const int FAKE_INT = -1;
static TBitField FAKE_BITFIELD(1);
static TSet FAKE_SET(1);

TSet::TSet(int len) : bitField(len)
{}

// конструктор копирования
TSet::TSet(const TSet &set) : bitField(set.bitField)
{}

// конструктор преобразования типа
TSet::TSet(const TBitField &bf) : bitField(bf)
{}

TSet::operator TBitField()
{
  return bitField;
}

int TSet::GetMaxPower(void) const // получить макс. к-во эл-тов
{
  return bitField.GetLength();
}

bool TSet::IsMember(const int Elem) const // элемент множества?
{
  return bitField.GetBit(Elem);
}

void TSet::InsElem(const int Elem) // включение элемента множества
{
  bitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem) // исключение элемента множества
{
  bitField.ClrBit(Elem);
}

// теоретико-множественные операции

TSet& TSet::operator=(const TSet &s) // присваивание
{
  bitField = s.bitField;
    return *this;
}

bool TSet::operator==(const TSet &s) const // сравнение
{
    return bitField == s.bitField;
}

bool TSet::operator!=(const TSet &s) const // сравнение
{
    return bitField != s.bitField;
}

TSet TSet::operator+(const TSet &s) // объединение
{
  TSet res(0);
  res.bitField = bitField | s.bitField;
  return res;
}

TSet TSet::operator+(const int Elem) // объединение с элементом
{
  TSet res(*this);
  res.InsElem(Elem);
  return res;
}

TSet TSet::operator-(const int Elem) // разность с элементом
{
  TSet res(*this);
  res.DelElem(Elem);
  return res;
}

TSet TSet::operator*(const TSet &s) // пересечение
{
  TSet res(0);
  res.bitField = bitField & s.bitField;
  return res;
}

TSet TSet::operator~(void) // дополнение
{
  TSet res(*this);
  res.bitField = ~bitField;
  return res;
}

// перегрузка ввода/вывода

istream &operator>>(istream &istr, TSet &s) // ввод
{
  int capacity = 0, elem = 0;
  cout << "Enter capacity of set";
  istr >> capacity;
  if (capacity >= 0)
  {
    cout << "Enter element";
    istr >> elem;
    while (elem >= 0 && elem < s.GetMaxPower())
    {
      s.InsElem(s.GetMaxPower() - elem - 1);
      istr >> elem;
    }
    return istr;
  }
  else
    throw "Error";
}

ostream& operator<<(ostream &ostr, const TSet &s) // вывод
{
  for (int i = 0; i < s.GetMaxPower(); i++)
  {
    if (s.IsMember(s.GetMaxPower() - i - 1))
      ostr << i << "/n";
  }
  return ostr;
}
