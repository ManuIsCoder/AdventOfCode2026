#include <iostream>
#include <string>

using namespace std;

class Human 
{
    int age;
    float money;
    bool married;

    public:
        Human(string name_, float money_, int age_, bool married_)
        {
            age = age_;
            name = name_;
            money = money_;
            married = married_;
        }

        string name;
        void sayHello()
        {
            cout << "\nHello! My name is " << name << " and I have " << money << " money\n";
        }
        void sayAge();
        bool isMarried();
};

int main()
{
    char Hello[] = "This is an array\n";
    string name = "Manuel";

    Human manu("Manuel",150.4,18,false);
    manu.sayHello();

    if(manu.isMarried())
    {
        cout << "\nEsta casado\n";
    }
    else
    {
        cout << "\nNo esta cadado\n";
    }

    int number = 0;
    cin >> number;
    cout << "your number is" << number;

    return 0;
}

void Human::sayAge()
{
    cout << "\nMy age is " << age;
}

bool Human::isMarried()
{
    return married;
}