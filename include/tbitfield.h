// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.h - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#ifndef __BITFIELD_H__
#define __BITFIELD_H__
#include <iostream>

using namespace std;

typedef unsigned int TELEM;

class TBitField
{
private:
	int  bitLen; // длина битового поля 
	TELEM* pMem; // память для битового поля
	int  memLen; // количество элементов Мем для представления битового поля

	// методы реализации
	int   GetMemIndex(const int n) const; // индекс в pМем для бита n       
	TELEM GetMemMask(const int n) const; // битовая маска для бита n       

public:
	TBitField(int len);
	TBitField(const TBitField& bf);
	~TBitField();


	int GetLength(void) const;      // получить количество битов           
	void SetBit(const int n);       // установить бит                       
	void ClrBit(const int n);       // очистить бит                         
	int  GetBit(const int n) const; // получить значение бита               


	int operator==(const TBitField& bf) const; // сравнение                 
	int operator!=(const TBitField& bf) const; // сравнение
	TBitField& operator=(const TBitField& bf); // присваивание              
	TBitField  operator|(const TBitField& bf); // операция "или"            
	TBitField  operator&(const TBitField& bf); // операция "и"              
	TBitField  operator~(void);                // отрицание 
	friend istream& operator>>(istream& istr, TBitField& bf);       //      (#О7)
	friend ostream& operator<<(ostream& ostr, const TBitField& bf); //      (#П4)
};
/// Структура хранения битового поля
//   бит.поле - набор битов с номерами от 0 до BitLen
//   массив pМем рассматривается как последовательность MemLen элементов
//   биты в эл-тах pМем нумеруются справа налево (от младших к старшим)
// О8 Л2 П4 С2

#endif