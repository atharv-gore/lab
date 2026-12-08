/*
1)	Write a program in C++/JAVA to implement
a.	 Unipolar NRZ, Polar
b.	NRZ, NRZ Inverted, Bipolar Encoding
c.	 Manchester Encoding and Differential Manchester Encoding.

*/

#include <bits/stdc++.h>
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;
    cout << "Enter bits: ";
    cin >> s;
    int n = s.length();

    // 1. Unipolar NRZ: 1 -> +1, 0 -> 0
    cout << "Unipolar NRZ : ";
    for (int i = 0; i < n; i++){
        cout << (s[i] == '1' ? 1 : 0) << " ";
    }

    // 2. Polar NRZ-L: 1 -> +1, 0 -> -1
    cout << "\nPolar NRZ-L  : ";
    for (int i = 0; i < n; i++){
        cout << (s[i] == '1' ? 1 : -1) << " ";
    }

    // 3. NRZ-I: 1 -> invert, 0 -> same
    cout << "\nNRZ-I        : ";
    int level = -1;
    for (int i = 0; i < n; i++){
        if(s[i]=='1') level = -level;
        cout<<level<<" ";
    }

    // 4. Bipolar AMI: 0 -> 0, 1 -> alternate +1/-1
    cout << "\nBipolar AMI  : ";
    int last  = -1;
    for (int i = 0; i < n; i++)
    {
        if(s[i] == '1'){
            last = -last;
            cout<<last<<" ";
        }
        else cout << 0 <<" ";
    }

    // 5. Manchester: 1 -> low,high (-1 1)  0 -> high,low (1 -1)
    cout << "\nManchester   : ";
    for (int i = 0; i < n; i++)
    {
        if(s[i] == '1') cout<< "(-1 1) ";
        else cout << "(1 -1) ";
    }
    
    // 6. Differential Manchester: 0 -> transition at start, 1 -> no transition at start
    cout << "\nDiff Manch.  : ";
    level=-1;
    for (int i = 0; i < n; i++)
    {
        if(s[i] == '0') level = -level;
        cout<<'('<<level<<" ";
        level = -level;
        cout<<level<<") ";
    }

    cout<<endl;
    return 0;
}