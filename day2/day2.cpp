#include <iostream>
#include <string>
#include <fstream> //Para leer archivos
#include <vector> //Para listas dinamicas
#include <utility> // para las tuplas
#include <algorithm> //para ordenar la lista
using namespace std;


void countSteps(int& number_of_steps, string filename)
{
    string steps = "roygbv";    //secuencia de pasos

    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return;
    }

    char c;
    int flag = 0;

    while (inFile.get(c))
    {
        while(true)
        {

        number_of_steps++;
        flag++;

        if(flag >= steps.size())
        {
            flag=0;
        }

        if(c==steps[flag])
        {
            break;
        }
        }
    }
    inFile.close();
}

void countStepsOP(int& number_of_steps, string filename)
{
    string steps = "roygbv";    // secuencia de pasos

    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return;
    }

    int counts[6] = {0}; 
    int totalInstructions = 0;

    char c;
    while (inFile.get(c))
    {
        size_t pos = steps.find(c);
        if (pos != string::npos)
        {
            counts[pos]++;
            totalInstructions++;
        }
    }
    inFile.close();

    int flag = 0; 

    for (int stepIdx = 0; stepIdx < totalInstructions; stepIdx++)
    {
        for (int dist = 6; dist >= 1; dist--)
        {
            int nextFlag = (flag + dist) % static_cast<int>(steps.size());
            if (counts[nextFlag] > 0)
            {
                counts[nextFlag]--;
                number_of_steps += dist;
                flag = nextFlag;
                break;
            }
        }
    }
}

int main()
{
    string filename;
    cout << "File name: ";
    getline(cin, filename);

    int number_of_steps = 0;
    countSteps(number_of_steps, filename);
    cout << "The number of steps with normal function is: " << number_of_steps << endl;

    number_of_steps = 0;
    countStepsOP(number_of_steps, filename);
    cout << "The number of steps with optimized function is: " << number_of_steps << endl;
    return 0;
}