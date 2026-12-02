#include <QTest>
#include "test_validator.h"
#include "test_contact.h"

int main(int argc, char *argv[])
{
    int result = 0;

    {
        TestValidator test_validator;
        result += QTest::qExec(&test_validator, argc, argv);
    }

    {
        TestContact test_contact;
        result += QTest::qExec(&test_contact, argc, argv);
    }

    return result;
}
