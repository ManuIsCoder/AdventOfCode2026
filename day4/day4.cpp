#include <iostream>
#include <string>
#include <fstream> //Para leer archivos
#include <vector> //Para listas dinamicas
#include <algorithm> //para ordenar la lista
#include <utility> // para las tuplas
using namespace std;


string createPatter(string alfabet, int maxSize, string codebar)
{
    for (int L = 1; L <= maxSize; L++)
    {
        string patron(L, '?');
        bool ok = true;

        for (int i = 0; i < (int)codebar.size() && ok; i++)
        {
            if (codebar[i] == '?') continue;
            char &p = patron[i % L];
            if (p == '?')
                p = codebar[i];
            else if (p != codebar[i])
                ok = false;
        }

        if (ok)
        {
            for (char &p : patron)
                if (p == '?') p = alfabet[0];
            return patron;
        }
    }
    return codebar;
}

string getColorPattern(string barcode,string barcode_colors)
{
    int unidentified_color = 0;
    string checked_colors = "";
    for(int i=0;i<barcode.size();i++)   //Obtener cantidad de ?
    {
        if(barcode[i]=='?')
        {
            unidentified_color++;
        }
        else
        {
            if(find(checked_colors.begin(),checked_colors.end(),barcode[i]) != checked_colors.end())
            {
                checked_colors += barcode[i];
            }
        }
    }
    if(unidentified_color == barcode.size())    //Si todos son ?
    {
        return string(1,barcode_colors[1]);
    }

    //Crea y verificar todos los posibles patrones
    return createPatter(barcode_colors,barcode.size(),barcode);
}

int fewestInstructions(string filename,string barcode_colors)
{
    int totalInstructions = 0;
    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return -1;
    }

    char c;
    string barcode = "";
    while(inFile.get(c))
    {
        if(c== '\n')
        {   
            totalInstructions += getColorPattern(barcode,barcode_colors).size();
            barcode = "";
            continue;
        }
        barcode +=c;
    }
    if (!barcode.empty())
        totalInstructions += getColorPattern(barcode,barcode_colors).size();

    return totalInstructions;

}

int oneBigBar (string filename, string barcode_colors)
{
    int totalInstructions = 0;
    ifstream inFile(filename);

    if (!inFile.is_open())
    {
        cout << "\nERROR: File not found" << endl;
        return -1;
    }

    char c;
    string barcode = "";
    while(inFile.get(c))
    {
        if(c== '\n')
            continue;
        barcode +=c;
    }
    if (!barcode.empty())
        totalInstructions += getColorPattern(barcode,barcode_colors).size();

    return totalInstructions;
}
int main()
{
    string barcode_colors = "roygbv";
    string filename;
    cout << "Insert the name of the file: ";
    cin >> filename;
    
    cout << "The result is: " << fewestInstructions(filename, barcode_colors) <<endl;
    cout << "And for the long codebar is: " << oneBigBar(filename, barcode_colors) << endl;
    return 0;
}