#include "tbitfield.h"
#include <stdexcept>
#include <algorithm>

constexpr int BITSIZE = 8 * sizeof(TELEM);

TBitField::TBitField(int len)
{
  if (len < 0)
  {
    throw std::invalid_argument("Negative length");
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
    pMem = new TELEM[memLen];
    for (int i = 0; i < memLen; i++)
      pMem[i] = 0;
  }
}

TBitField::TBitField(const TBitField& bf)
{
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
}

int TBitField::GetMemIndex(const int n) const
{
  if (n < 0 || n >= bitLen)
    throw std::invalid_argument("Bit index out of range");
  return n / BITSIZE;
}

TELEM TBitField::GetMemMask(const int n) const
{
  if (n < 0 || n >= bitLen)
    throw std::invalid_argument("Bit index out of range");
  return static_cast<TELEM>(1) << (n % BITSIZE);
}

int TBitField::GetLength(void) const
{
  return bitLen;
}

void TBitField::SetBit(const int n)
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Bit index out of range");
  int i = GetMemIndex(n);
  TELEM mask = GetMemMask(n);
  pMem[i] |= mask;
}

void TBitField::ClrBit(const int n)
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Bit index out of range");
  int i = GetMemIndex(n);
  TELEM mask = ~GetMemMask(n);
  pMem[i] &= mask;
}

bool TBitField::GetBit(const int n) const
{
  if ((n < 0) || (n >= bitLen))
    throw std::invalid_argument("Bit index out of range");
  int i = GetMemIndex(n);
  TELEM mask = GetMemMask(n);
  return (pMem[i] & mask) != 0;
}

bool TBitField::operator==(const TBitField& bf) const
{
  if (bitLen != bf.bitLen)
    return false;

  for (int i = 0; i < memLen; i++)
    if (pMem[i] != bf.pMem[i])
      return false;

  return true;
}

bool TBitField::operator!=(const TBitField& bf) const
{
  return !(*this == bf);
}

TBitField& TBitField::operator=(const TBitField& bf)
{
  if (this != &bf)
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
  }
  return *this;
}

TBitField& TBitField::operator=(TBitField&& bf) noexcept
{
  if (this != &bf)
  {
    delete[] pMem;
    bitLen = bf.bitLen;
    memLen = bf.memLen;
    pMem = bf.pMem;
    bf.pMem = nullptr;
    bf.bitLen = 0;
    bf.memLen = 0;
  }
  return *this;
}

TBitField TBitField::operator|(const TBitField& bf)
{
  int maxLen = std::max(bitLen, bf.bitLen);
  TBitField res(maxLen);
  int minMemLen = std::min(memLen, bf.memLen);

  for (int i = 0; i < minMemLen; i++)
    res.pMem[i] = pMem[i] | bf.pMem[i];

  if (memLen > bf.memLen)
  {
    for (int i = minMemLen; i < memLen; i++)
      res.pMem[i] = pMem[i];
  }
  else
  {
    for (int i = minMemLen; i < bf.memLen; i++)
      res.pMem[i] = bf.pMem[i];
  }

  int bitsInLastCell = res.bitLen % BITSIZE;
  if (bitsInLastCell != 0)
  {
    TELEM mask = (static_cast<TELEM>(1) << bitsInLastCell) - 1;
    res.pMem[res.memLen - 1] &= mask;
  }

  return res;
}

TBitField TBitField::operator&(const TBitField& bf)
{
  int maxLen = std::max(bitLen, bf.bitLen);
  TBitField res(maxLen);
  int minMemLen = std::min(memLen, bf.memLen);

  for (int i = 0; i < minMemLen; i++)
    res.pMem[i] = pMem[i] & bf.pMem[i];

  int bitsInLastCell = res.bitLen % BITSIZE;
  if (bitsInLastCell != 0)
  {
    TELEM mask = (static_cast<TELEM>(1) << bitsInLastCell) - 1;
    res.pMem[res.memLen - 1] &= mask;
  }

  return res;
}

TBitField TBitField::operator~(void)
{
  TBitField res(bitLen);
  for (int i = 0; i < memLen; i++)
    res.pMem[i] = ~pMem[i];

  int bitsInLastCell = bitLen % BITSIZE;
  if (bitsInLastCell != 0)
  {
    TELEM mask = (static_cast<TELEM>(1) << bitsInLastCell) - 1;
    res.pMem[memLen - 1] &= mask;
  }

  return res;
}

std::istream& operator>>(std::istream& istr, TBitField& bf)
{
  int len;
  istr >> len;
  TBitField temp(len);
  for (int i = 0; i < len; i++)
  {
    int bit;
    istr >> bit;
    if (bit)
      temp.SetBit(i);
    else
      temp.ClrBit(i);
  }
  bf = std::move(temp);
  return istr;
}

std::ostream& operator<<(std::ostream& ostr, const TBitField& bf)
{
  for (int i = 0; i < bf.bitLen; i++)
    ostr << (bf.GetBit(i) ? '1' : '0');
  return ostr;
}