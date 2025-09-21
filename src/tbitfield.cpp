// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"

// Fake variables used as placeholders in tests
//static const int FAKE_INT = -1;
//static TBitField FAKE_BITFIELD(1);

TBitField::TBitField(size_t len)
{
    BitLen = len;
    MemLen = (BitLen + sizeof(TELEM) * 8 - 1) / (sizeof(TELEM) * 8);
    try {
        pMem = new TELEM[MemLen];
    }
    catch (std::bad_alloc&) {
        throw;
	}

    for (size_t i = 0; i < MemLen; i++) {
        pMem[i] = 0;
	}
}

TBitField::TBitField(const TBitField &bf) // конструктор копирования
{
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    try {
        pMem = new TELEM[MemLen];
    }
    catch (std::bad_alloc&) {
        throw;
    }

    for (size_t i = 0; i < MemLen; i++) {
        pMem[i] = bf.pMem[i];
    }
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Index is out of range");
	}
	size_t bitsPerElem = sizeof(TELEM) * 8;
    return floor(n / bitsPerElem);
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Index is out of range");
    }
    int bitsPerElem = sizeof(TELEM) * 8;
    return (static_cast<TELEM>(1) << (n % bitsPerElem));
}

// доступ к битам битового поля

int TBitField::GetLength(void) const noexcept // получить длину (к-во битов)
{
    return BitLen;
}

void TBitField::SetBit(const int n)  // установить бит
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Index is out of range");
	}
	int myTelemIndex = this->GetMemIndex(n);
    pMem[myTelemIndex] = (pMem[myTelemIndex] | (this->GetMemMask(n)));
}

void TBitField::ClrBit(const int n) // очистить бит
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Index is out of range");
    }
	int myTelemIndex = this->GetMemIndex(n);
    pMem[myTelemIndex] = (pMem[myTelemIndex] & (~this->GetMemMask(n)));
}

bool TBitField::GetBit(const int n) const // получить значение бита
{
    if (n < 0 || n >= BitLen) {
        throw std::out_of_range("Index is out of range");
    }
    return (pMem[this->GetMemIndex(n)] & (this->GetMemMask(n))) != 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf)
{
    if (this != &bf) {
        if (MemLen != bf.MemLen) {
            TELEM* newMem = nullptr;
            try {
                newMem = new TELEM[bf.MemLen];
            }
            catch (std::bad_alloc&) {
                throw;
            }
            delete[] pMem;
            pMem = newMem;
            MemLen = bf.MemLen;
        }
        BitLen = bf.BitLen;
        for (size_t i = 0; i < MemLen; i++) {
            pMem[i] = bf.pMem[i];
        }
    }
    return *this;
}

bool TBitField::operator==(const TBitField &bf) const noexcept// сравнение
{
    if (BitLen != bf.BitLen)
        return false;

    int bitsPerElem = sizeof(TELEM) * 8;
    int fullElems = BitLen / bitsPerElem;
    int remainingBits = BitLen % bitsPerElem;

    // Compare all full elements
    for (int i = 0; i < fullElems; ++i) {
        if (pMem[i] != bf.pMem[i])
            return false;
    }
    
    // Compare the remaining bits in the last element, if any
    if (remainingBits > 0) {
        TELEM mask = (static_cast<TELEM>(1) << remainingBits) - 1;
        if ((pMem[fullElems] & mask) != (bf.pMem[fullElems] & mask))
            return false;
    }
    
    return true;
}

bool TBitField::operator!=(const TBitField &bf) const noexcept// сравнение
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) const// операция "или"
{
	TBitField result((MemLen > bf.MemLen) ? BitLen : bf.BitLen);

    for (size_t i = 0; i < std::min(MemLen, bf.MemLen); i++) {
        result.pMem[i] = this->pMem[i] | bf.pMem[i];
	}

    if (MemLen > bf.MemLen) {
        for (size_t i = bf.MemLen; i < MemLen; i++) {
            result.pMem[i] = this->pMem[i];
        }
    }
    else {
        for (size_t i = MemLen; i < bf.MemLen; i++) {
            result.pMem[i] = bf.pMem[i];
        }
    }

    return result;
}

TBitField TBitField::operator&(const TBitField &bf) const
{
    int resultLen = std::max(BitLen, bf.BitLen);
    TBitField result(resultLen);

    int minLen = std::min(MemLen, bf.MemLen);
    for (int i = 0; i < minLen; i++) {
        result.pMem[i] = this->pMem[i] & bf.pMem[i];
    }
    // The rest of result.pMem[] is already zero-initialized by the constructor

    return result;
}

TBitField TBitField::operator~(void) const noexcept // отрицание
{
    TBitField result(BitLen);
    int bitsPerElem = sizeof(TELEM) * 8;
    for (int i = 0; i < MemLen; i++) {
        result.pMem[i] = ~pMem[i];
    }
    // Zero out unused bits in the last element
    int unusedBits = MemLen * bitsPerElem - BitLen;
    if (unusedBits > 0) {
        TELEM mask = (static_cast<TELEM>(1) << (bitsPerElem - unusedBits)) - 1;
        result.pMem[MemLen - 1] &= mask;
    }
    return result;
}

// ввод/вывод

istream &operator>>(istream &istr, TBitField &bf) // ввод
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    size_t bit_size = bf.GetLength();
    std::string input_string = "";
    std::string temp_string = "";
    input_string.resize(bit_size, '0');
    temp_string.resize(bit_size, '0');

    //std::cout << "String size: " << input_string.size() << "\t" << input_string << std::endl;

    //std::cout << "Please input the bitfield: ";

    getline(std::cin, temp_string);

    for (size_t j = 0; j < temp_string.size(); j++)
    {
        input_string[j] = temp_string[j];
    }

    for (size_t i = 0; i < bit_size; i++)
    {
        if (input_string[i] == '1')
        {
            bf.SetBit(i);
        }
        else if (input_string[i] == '0')
        {
            bf.ClrBit(i);
        }
        else
        {
            break;
        }
    }

    if (std::cin.fail())
    {
        std::cin.ignore();
        std::cin.clear();
    }
    return istr;
}

ostream &operator<<(ostream &ostr, const TBitField &bf) // вывод
{

    std::string output_str = "";
    size_t bit_size = bf.GetLength();

    for (size_t i = 0; i < bit_size; i++)
    {
        if (bf.GetBit(i))
        {
            output_str.append("1");
        }
        else
        {
            output_str.append("0");
        }
    }

    std::cout << output_str << std::endl;

    return ostr;
}
