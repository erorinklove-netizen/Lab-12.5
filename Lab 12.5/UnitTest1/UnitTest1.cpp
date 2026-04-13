#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\Lab 12.5\Lab 12.5.cpp" // Шлях до вашого файлу з кодом

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace StackTests
{
	TEST_CLASS(StackLogicTests)
	{
	public:

		// Тест функції додавання в стек
		TEST_METHOD(TestPush)
		{
			Node* top = nullptr;
			push(top, "test");

			Assert::IsNotNull(top);            // Перевіряємо, чи стек не порожній
			Assert::AreEqual(string("test"), top->word); // Перевіряємо значення

			clearStack(top);
		}

		// Тест черговості LIFO (Last In, First Out)
		TEST_METHOD(TestLIFOOrder)
		{
			Node* top = nullptr;
			push(top, "first");
			push(top, "second");

			// Останнім додали "second", отже він має бути зверху
			Assert::AreEqual(string("second"), top->word);

			clearStack(top);
		}

		// Тест очищення стеку
		TEST_METHOD(TestClearStack)
		{
			Node* top = nullptr;
			push(top, "data");
			clearStack(top);

			Assert::IsNull(top); // Після очищення top має бути NULL
		}
	};
}