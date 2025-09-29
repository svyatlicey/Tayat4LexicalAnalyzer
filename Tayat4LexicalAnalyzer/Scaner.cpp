#define _CRT_SECURE_NO_WARNINGS

#include "Scaner.h"
#include <fstream>
#include <sstream>
#include <iostream>

Type_lex keyword[maxKeyword] =
{
	"int", "bool", "double", "void","return", "main", "class", "if", "else", "True", "False"
};

int indexKeyword[maxKeyword] =
{
	TInt, TBool, TDouble, TVoid,TReturn, TMain, TClass, TIf, TElse, TTrue, TFalse
};

void Scaner::PutUK(int uk)
{
	if (uk >= 0 && uk <= maxText)
		this->uk = uk;
}

int Scaner::GetUK()
{
	return uk;
}

void Scaner::PrintError(const char* error, const char* text)
{
	if (text[0] == '\0')
		std::cout << error << std::endl;
	else
		std::cout << error << " " << text << std::endl;
}

int Scaner::UseScaner(Type_lex lex)
{

	int i = 0;
	lex[0] = '\0';
start:
	while (text[uk] == ' ' || text[uk] == '\t' || text[uk] == '\n')
		uk++;
	i = 0;

	// Конец программы
	if (text[uk] == '\0')
	{
		lex[i++] = '#';
		lex[i] = '\0';
		return TEnd;
	}

	// Однострочные и многострочные комментарии и деление
	if (text[uk] == '/')
	{
		uk++;
		
		if (text[uk] == '/')
		{
			std::cout << "Обнаружен однострочный комментарий" << std::endl;
			uk++;
			while (text[uk] != '\n' && text[uk] != '\0')
				uk++;
			goto start;
		}
		else if (text[uk] == '*') 
		{
			std::cout << "Обнаружен многострочный коментарий" << std::endl;
			uk++;
			while (text[uk] != '\0')
			{
				if (text[uk] == '*' && text[uk + 1] == '/')
				{
					uk += 2; // Пропускаем "*/"
					goto start;
				}
				uk++;
			}
		}
		else
		{
			// Деление
			uk++;
			lex[i++] = '/';
			lex[i++] = '\0';
			return TDiv;
		}
	}

	//Обработка TConstInt и TConstFloat(начинающихся с цифры)
	if (isdigit(text[uk]))
	{
		i = 0;

		// Обработка чисел, начинающихся с 0
		if (text[uk] == '0')
		{
			lex[i++] = text[uk++];

			// Если после 0 идет цифра - ошибка (например, 0123)
			if (isdigit(text[uk]))
			{
				// Читаем оставшиеся цифры (для вывода в ошибке)
				while (isdigit(text[uk]) && i < maxLex - 1)
				{
					lex[i++] = text[uk++];
				}
				lex[i] = '\0';
				PrintError("Восьмеричные числа не поддерживаются", lex);
				return TErr;
			}

			// Проверка на вещественное число (0.123)
			if (text[uk] == '.')
			{
				lex[i++] = text[uk++]; // Добавляем точку

				// Проверяем, что после точки есть цифры
				if (!isdigit(text[uk]))
				{
					lex[i] = '\0';
					PrintError("Некорректная вещественная константа", lex);
					return TErr;
				}

				// Читаем дробную часть
				while (isdigit(text[uk]) && i < maxLex - 1)
				{
					lex[i++] = text[uk++];
				}

				lex[i] = '\0';
				return TConstFloat;
			}

			// Просто 0
			lex[i] = '\0';
			return TConstInt;
		}
		else
		{
			// Числа, начинающиеся с 1-9
			while (isdigit(text[uk]) && i < maxLex - 1)
			{
				lex[i++] = text[uk++];
			}

			// Проверка на вещественное число (123.45)
			if (text[uk] == '.' && i < maxLex - 1)
			{
				lex[i++] = text[uk++]; // Добавляем точку

				// Проверяем, что после точки есть цифры
				if (!isdigit(text[uk]))
				{
					lex[i] = '\0';
					PrintError("Некорректная вещественная константа", lex);
					return TErr;
				}

				// Читаем дробную часть
				while (isdigit(text[uk]) && i < maxLex - 1)
				{
					lex[i++] = text[uk++];
				}

				lex[i] = '\0';
				return TConstFloat;
			}

			// Целое число
			lex[i] = '\0';
			return TConstInt;
		}
	}

	// Обработка TDot и TConstFloat (начинающихся с точки)
	if (text[uk] == '.')
	{
		i = 0;

		// Сохраняем точку
		lex[i++] = text[uk++];

		// Если после точки идут цифры - это вещественное число (.123)
		if (isdigit(text[uk]))
		{
			// Читаем дробную часть
			while (isdigit(text[uk]) && i < maxLex - 1)
			{
				lex[i++] = text[uk++];
			}

			lex[i] = '\0';
			return TConstFloat;
		}
		else
		{
			// Одиночная точка - возвращаем TDot
			lex[i] = '\0';
			return TDot;
		}
	}

	// Идентификаторы и булевы константы
	if (isalpha(text[uk]) || text[uk] == '_')
	{
		while ((isalnum(text[uk]) || text[uk] == '_') && i < maxLex - 1)
		{
			lex[i++] = text[uk++];
		}
		lex[i] = '\0';

		if (i == maxLex - 1 && (isalnum(text[uk]) || text[uk] == '_'))
		{
			while (isalnum(text[uk]) || text[uk] == '_')
				uk++;
			PrintError("Идентификатор превышает максимальную длину лексемы", lex);
			return TErr;
		}

		// Проверка ключевых слов
		for (int j = 0; j < maxKeyword; j++)
		{
			if (strcmp(lex, keyword[j]) == 0)
			{
				return indexKeyword[j];
			}
		}

		// Проверка на булевы константы
		if (strcmp(lex, "true") == 0 || strcmp(lex, "false") == 0)
		{
			return TConstBool;
		}

		return TIdent;
	}

	// Знаки операций
	switch (text[uk])
	{
	case ',': uk++; lex[i++] = ','; lex[i] = '\0'; return TComma;
	case ';': uk++; lex[i++] = ';'; lex[i] = '\0'; return TSemicolon;
	case '(': uk++; lex[i++] = '('; lex[i] = '\0'; return TLeftBracket;
	case ')': uk++; lex[i++] = ')'; lex[i] = '\0'; return TRightBracket;
	case '{': uk++; lex[i++] = '{'; lex[i] = '\0'; return TLeftBrace;
	case '}': uk++; lex[i++] = '}'; lex[i] = '\0'; return TRightBrace;
	case '+': uk++; lex[i++] = '+'; lex[i] = '\0'; return TAdd;
	case '-': uk++; lex[i++] = '-'; lex[i] = '\0'; return TSub;
	case '*': uk++; lex[i++] = '*'; lex[i] = '\0'; return TMul;
	case '%': uk++; lex[i++] = '%'; lex[i] = '\0'; return TMod;
	case '=':
		uk++;
		lex[i++] = '=';
		if (text[uk] == '=')
		{
			uk++;
			lex[i++] = '=';
			lex[i] = '\0';
			return TEq;
		}
		else
		{
			lex[i] = '\0';
			return TEval;
		}
	case '!':
		uk++;
		lex[i++] = '!';
		if (text[uk] == '=')
		{
			uk++;
			lex[i++] = '=';
			lex[i] = '\0';
			return TNe;
		}
		else
		{
			lex[i] = '\0';
			PrintError("Неожиданный токен", lex);
			return TErr;
		}
	case '>':
		uk++;
		lex[i++] = '>';
		if (text[uk] == '=')
		{
			uk++;
			lex[i++] = '=';
			lex[i] = '\0';
			return TGe;
		}
		else
		{
			lex[i] = '\0';
			return TGt;
		}
	case '<':
		uk++;
		lex[i++] = '<';
		if (text[uk] == '=')
		{
			uk++;
			lex[i++] = '=';
			lex[i] = '\0';
			return TLe;
		}
		else
		{
			lex[i] = '\0';
			return TLt;
		}
	default:
		lex[i++] = text[uk];
		lex[i] = '\0';
		PrintError("Лексическая ошибка в", lex);
		uk++;
		return TErr;
	}
}

void Scaner::GetData(const char* filename)
{
	std::ifstream file(filename);
	if (file.is_open())
	{
		std::stringstream buffer;
		buffer << file.rdbuf();

		strncpy(text, buffer.str().c_str(), maxText - 1);
		text[maxText - 1] = '\0';

		std::cout << text << std::endl;
		std::cout << "\n........................................................................................................................\n\n\n";
	}
	else
	{
		PrintError("Ошибка открытия файла!", filename);
		return;
	}
}

Scaner::Scaner(const char* filename)
{
	GetData(filename);
	PutUK(0);
}
