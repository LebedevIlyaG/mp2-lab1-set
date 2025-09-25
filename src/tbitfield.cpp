
#include "tbitfield.h"
#include <stdexcept>

// Fake variables used as placeholders in tests
static const int FAKE_INT = -1;
static TBitField FAKE_BITFIELD(1);

constexpr int BITSIZE = 8 * sizeof(TELEM);

TBitField::TBitField(int len)
{
  if (len < 0)
  {
    throw ("Negative length");
  }
  else if (len == 0)
  {
    bitLen = 0;
    pMem = nullptr;
    memLen = 0;
  }
  else
  {
    bitLen = len;
    memLen = (len + BITSIZE - 1) / BITSIZE;
    pMem = new TELEM[memLen]{0};
  }
}

TBitField::TBitField(const TBitField& bf)
{
  bitLen = bf.bitLen;
  memLen = bf.memLen;
  if (bf.pMem != nullptr) {
    pMem = new TELEM[memLen]{0};
    for (int i = 0; i < memLen; i++)
      pMem[i] = bf.pMem[i];
  }
  else {
    pMem = nullptr;
  }
}

TBitField::TBitField(TBitField&& bf) noexcept
{
  bitLen = bf.bitLen;
  memLen = bf.memLen;
  pMem = bf.pMem;
  bf.pMem = nullptr;
  bf.bitLen = 0;
  bf.memLen = 0;
}

TBitField::~TBitField()
{
  delete[] pMem;
  bitLen = 0;
  memLen = 0;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
  if (n < 0 || n >= bitLen)
    throw std::invalid_argument("Negative length");
  return n / BITSIZE;
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
  if (n < 0 || n >= bitLen)
    throw std::invalid_argument("Negative length");
  return static_cast<TELEM>(1) << (n % BITSIZE);
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
  return bitLen;
}

void TBitField::SetBit(const int n)
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Negative length");
  int i = GetMemIndex(n);
  TELEM mask = GetMemMask(n);
  pMem[i] |= mask;
}

void TBitField::ClrBit(const int n) // очистить бит
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Negative length");
  int i = GetMemIndex(n);
  TELEM mask = ~GetMemMask(n);
  pMem[i] &= mask;
}

bool TBitField::GetBit(const int n) const
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Negative length");
  int i = GetMemIndex(n);
  TELEM mask = GetMemMask(n);
  return (pMem[i] & mask) != 0;
}
// битовые операции

bool TBitField::operator==(const TBitField& bf) const
{
  if (bitLen != bf.bitLen)
    return false;

  for (int i = 0; i < memLen; i++)
    if (pMem[i] != bf.pMem[i])
      return false;

  return true;
}

bool TBitField::operator!=(const TBitField& bf) const // сравнение
{
  if ((memLen == bf.memLen) && (bitLen == bf.bitLen))
    return false;
  for (int i = 0; i < bitLen; i++)
  {
    if (this->GetBit(i) == bf.GetBit(i))
      return false;
  }
  return true;
}


TBitField& TBitField::operator=(const TBitField& bf)
{
  delete[] pMem;

  bitLen = bf.bitLen;
  memLen = bf.memLen;

  if (bf.pMem != nullptr) {
    pMem = new TELEM[memLen];
    for (int i = 0; i < memLen; i++)
      pMem[i] = bf.pMem[i];
  }
  else {
    pMem = nullptr;
  }

  return *this;
}

TBitField& TBitField::operator=(TBitField&& bf) noexcept
{
  if (*this != bf)
  {
    bitLen = bf.bitLen;
    memLen = bf.memLen;
    pMem = bf.pMem;
    bf.pMem = nullptr;
    bf.bitLen = 0;
    bf.memLen = 0;
    return *this;
  }
  return *this;
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"
{
  if (!bf.pMem)
    throw("Error");
  if (!pMem)
    throw("Error");
  TBitField res((bitLen > bf.bitLen) ? bitLen : bf.bitLen);
  for (int i = 0; i < ((memLen < bf.memLen) ? memLen : bf.memLen); ++i)
    res.pMem[i] = pMem[i] | bf.pMem[i];
  if (memLen > bf.memLen)
    for (int i = bf.memLen + 1; i < res.memLen; ++i)
      res.pMem[i] = pMem[i];
  else
    for (int i = memLen + 1; i < res.memLen; ++i)
      res.pMem[i] = bf.pMem[i];

  return TBitField(res);
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"
{
  if (!bf.pMem)
    throw("Error");
  if (!pMem)
    throw("Error");

  TBitField res((bitLen > bf.bitLen) ? bitLen : bf.bitLen);
  int min = ((memLen < bf.memLen) ? memLen : bf.memLen);
  for (int i = 0; i < min; ++i)
    res.pMem[i] = pMem[i] & bf.pMem[i];
  return TBitField(res);
}

TBitField TBitField::operator~(void) // отрицание
{
  TBitField res(bitLen);

  
  for (int i = 0; i < memLen; ++i)
    res.pMem[i] = ~pMem[i];

 
  if (memLen > 0) {
    int bitsInLastCell = bitLen % BITSIZE;
    if (bitsInLastCell != 0) {
      TELEM mask = (static_cast<TELEM>(1) << bitsInLastCell) - 1;
      res.pMem[memLen - 1] &= mask;
    }
  }

  return res;
}

// ввод/вывод

istream &operator>>(istream &istr, TBitField &bf) // ввод
{
  int len;
  std::cout << "Enter count of bits: ";
  istr >> len;

  if (len <= 0)
    throw("Error");

  TBitField res(len);
  std::cout << "\nEnter bits: \n";

  for (int i = len - 1; i >= 0; i--) {
    char c;
    istr >> c;

    if (c == '1') {
      res.SetBit(i);
    }
  }

  bf = std::move(res);
  return istr;
}

ostream &operator<<(ostream &ostr, const TBitField &bf) // вывод
{
  ostr << "bitLen: " << bf.bitLen << '\n'
    << "memLen: " << bf.memLen << '\n'
    << "Field: " << '\n';
  for (int i = bf.bitLen - 1; i >= 0; i--)
    ostr << bf.GetBit(i);
  ostr << '\n';
  return ostr ;
}
