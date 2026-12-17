#include <iostream>
#include <string>
#include <fstream> //Para leer archivos
#include <vector> //Para listas dinamicas
#include <algorithm> //para ordenar la lista
#include <utility> // para las tuplas
using namespace std;

void countNumbers(vector<pair<int,int>>& pairList, vector<int> rawList)
{
    int raw_list_size = rawList.size();
    if(rawList.size()==0) return;

    pairList.push_back({rawList[0],1}); //para que la lista no comienze vacia
    for(int i=1; i < raw_list_size; i++)
    {
        for(int j=0; j< pairList.size(); j++)
        {
            if(rawList[i] == pairList[j].first)
            {
                pairList[j].second++;
                break;
            }
            else if(j==pairList.size()-1)
            {
                pairList.push_back({rawList[i],1});
            }
        }
    }
}

void getNumbers(vector<int>& numbersList) //devuelve una lista con todos los numeros
{
    string filename;

    cout << "\nFile name:";
    getline(cin,filename);

    ifstream inFile;

    inFile.open(filename);
    if (inFile.fail())
    {
        cout << "\nERROR: File not found" << endl;
        return;
    }

    char c;
    string number = "";
    while(inFile.get(c))
    {
        if(c == '\n')
        {
            numbersList.push_back(stoi(number)); //stoi convierte string a int
            number = "";
            continue;
        }

        number += c;
    }
    inFile.close();
}

int main()
{
    vector<int> numbersList;
    getNumbers(numbersList);

    vector<pair<int,int>> pairList;
    countNumbers(pairList,numbersList);

    int firstN;
    cout << "Insert the number of pairs to view: ";
    cin >> firstN;

    sort(pairList.begin(),pairList.end(),[](const pair<int,int>& a, const pair<int,int>& b)
    {
        return a.second > b.second;
    }); // ordeno con funcion lambda


    cout << "\nGreatest:" << endl;
    for(int i=0; i<firstN;i++)
    {
        cout << pairList[i].first << "->" << pairList[i].second << endl;
    }    

    cout << "\n\nLowest" << endl;
    for(int i=1; i<firstN+1;i++)
    {
        cout << pairList[pairList.size()-i].first << "->" << pairList[pairList.size()-i].second << endl;
    }

    cout << "\nEnd\n" << endl;
    return 0;
}
