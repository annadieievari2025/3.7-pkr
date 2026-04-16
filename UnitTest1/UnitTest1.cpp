#include "pch.h"
#include "CppUnitTest.h"
#include "../3.7/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(Test_replaceAll)
        {
            Node* head = nullptr;

            appendNode(head, 1);
            appendNode(head, 2);
            appendNode(head, 3);
            appendNode(head, 2);
            appendNode(head, 4);

            replaceAll(head, 2, 99);

            Assert::AreEqual(1, head->data);
            Assert::AreEqual(99, head->next->data);
            Assert::AreEqual(3, head->next->next->data);
            Assert::AreEqual(99, head->next->next->next->data);
            Assert::AreEqual(4, head->next->next->next->next->data);
        }
    };
}