#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define maxText 100000			// Максимальная длина текста
#define maxLex 100				// Максимальная длина лексемы
#define maxKeyword 11			// Максимальная длина массива ключевых слов


typedef char Type_mod[maxText]; // Текст
typedef char Type_lex[maxLex];  // Лексема

//Идентификатор
#define TIdent 1

//Константы
#define TConstInt 11
#define TConstBool 12
#define TConstFloat 13

//Ключевые слова
#define TInt 21
#define TBool 22
#define TDouble 23
#define TVoid 24
#define TReturn 25

#define TMain 31
#define TClass 32
#define TIf 33
#define TElse 34
#define TTrue 35
#define TFalse 36

//Cпециальные знаки
#define TComma  41			// ,
#define TSemicolon  42		// ;
#define TLeftBracket  43	// (
#define TRightBracket  44	// )
#define TLeftBrace  45		// {
#define TRightBrace  46		// }
#define TDot 47             // .
//Операции
#define TAdd 51		// +
#define TSub 52		// -
#define TMul 53		// *
#define TDiv 54		// /
#define TMod 55		// %
#define TEval 56	// =
#define TEq 57		// ==
#define TNe 58		// !=
#define TGt 59		// >
#define TLt 60		// <
#define TGe 61		// >=
#define TLe 62		// <=

//Дополнительно
#define TEnd 71
#define TErr 72
