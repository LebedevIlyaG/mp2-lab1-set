// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tset.cpp - Copyright (c) Гергель В.П. 04.10.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Множество - реализация через битовые поля

#include "tset.h"

// Fake variables used as placeholders in tests
static const int FAKE_INT = -1;
static TBitField FAKE_BITFIELD(1);
static TSet FAKE_SET(1);

TSet::TSet(size_t mp) : BitField(mp)
{
    MaxPower = mp;
}

// конструктор копирования
TSet::TSet(const TSet &s) : BitField(s.BitField)
{
	MaxPower = s.MaxPower;
}

// конструктор преобразования типа
TSet::TSet(const TBitField &bf) : BitField(bf)
{
	MaxPower = bf.GetLength();
}

TSet::operator TBitField()
{
    return BitField;
}

int TSet::GetMaxPower(void) const noexcept // получить макс. к-во эл-тов
{
    return MaxPower;
}

int TSet::IsMember(const int Elem) const // элемент множества?
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Wrong element index");
    }
    return BitField.GetBit(Elem);
}

void TSet::InsElem(const int Elem) // включение элемента множества
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Wrong element index");
    }
	BitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem) // исключение элемента множества
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Wrong element index");
    }
	BitField.ClrBit(Elem);
}

// теоретико-множественные операции

TSet& TSet::operator=(const TSet &s) // присваивание
{
    if (this != &s) {
        MaxPower = s.MaxPower;
        BitField = s.BitField;
	}
    return *this;
}

int TSet::operator==(const TSet &s) const // сравнение
{
    bool result = 1;

    if (MaxPower != s.MaxPower) {
        result = 0;
    }
    else if (BitField != s.BitField) {
        result = 0;
    }
    else {
        result = 1;
	}
    return result;
}

int TSet::operator!=(const TSet &s) const // сравнение
{
    return !(*this == s);
}

TSet TSet::operator+(const TSet &s) // объединение
{
    size_t resultMaxPower = std::max(MaxPower, s.MaxPower);
    TSet result(resultMaxPower);

    result.BitField = this->BitField | s.BitField;

    return result;
}

TSet TSet::operator+(const int Elem) // объединение с элементом
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Wrong element index");
	}
    else {
        TSet result(*this);
        result.InsElem(Elem);
		return result;
    }
}

TSet TSet::operator-(const int Elem) // разность с элемеzнтом
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw std::out_of_range("Wrong element index");
    }
    else {
        TSet result(*this);
        result.DelElem(Elem);
        return result;
    }
}

TSet TSet::operator*(const TSet &s) // пересечение
{
    const size_t lower_max_power = std::min(MaxPower, s.MaxPower);
    const size_t higher_max_power = std::max(MaxPower, s.MaxPower);
    TSet result(higher_max_power);

    for (size_t i = 0; i < lower_max_power; i++) {
        if (this->BitField.GetBit(i) && s.BitField.GetBit(i)) {
            result.BitField.SetBit(i);
        }
    }
    
    for (size_t i = higher_max_power; i < std::max(MaxPower, s.MaxPower) - 1; i++) {
        result.BitField.ClrBit(i);
    }

    return result;
}

TSet TSet::operator~(void) // дополнение
{
	TSet result(*this);
	result.BitField = ~BitField;
    return result;
}

// перегрузка ввода/вывода

istream &operator>>(istream &istr, TSet &s) // ввод
{
    std::vector<unsigned int> input_vector;
    unsigned int temp;

    if (istr.peek() == '{') {
        istr.ignore(1);
    }

    while (istr >> temp) {
        input_vector.push_back(temp);
        if (istr.peek() == ',') {
            istr.ignore(1);
        }
    }

    for (size_t i = 0; i < input_vector.size(); i++) {
        s.InsElem(input_vector[i]);
    }

    return istr;
}

ostream& operator<<(ostream &ostr, const TSet &s) // вывод
{
	ostr << '{';
	bool first = true;
	for (int i = 0; i < s.MaxPower; i++) {
		if (s.BitField.GetBit(i)) {
			if (!first) {
				ostr << ',';
			}
			ostr << i;
			first = false;
		}
	}
	ostr << '}';

    return ostr;
}
