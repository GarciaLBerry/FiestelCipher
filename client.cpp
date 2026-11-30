#include <cstdlib>
#include <string>
#include <cerrno>
#include <iostream>
#include <fstream>

using namespace std;

int roundFunction(int a, int b, int c) {
    return ((a + b) % 256) ^ c;
}

int fullRoundFunction(int a[], int b[], int k[], int size, int passOut[]) {
    for(int i = 0; i < size; i++) {
        passOut[i] = roundFunction(b[i], k[i], a[i]);
    }
    return 1;
}

int finalMerge(int a[], int b[], int k[], int size, int passOut[], int other[]) {
    fullRoundFunction(a, b, k, size/2, passOut);
    for(int i = size/2; i < size; i++) {
        passOut[i] = other[i];
    }
    return 1;
}

int printArray(int toPrint[], int size) {
    if(size <= 0) {
        return 0;
    }
    for(int i = 0; i < size - 1; i++) {
        cout << "[" << toPrint[i] << "], ";
    }
    cout << "[" << toPrint[size - 1] << "]";
    cout << "\n";
    return 1;
}

int makeStringFromArray(int toConv[], int size, string& passOut) {
    for(int i = 0; i < size; i++) {
        passOut += (char)toConv[i];
    }
    return 1;
}

int makeArrayFromString(string toConv, int size, int passOut[]) {
    for(int i = 0; i < size; i++) {
        passOut[i] = (int)toConv.at(i);
    }
    return 1;
}

int* encrypt(string in, string key) {
    if (in.length() % 2 != 0) {
        in += "_";
    }
    string l = in.substr(0, in.length()/2);
    string r = in.substr(in.length()/2, in.length() - in.length()/2);
    int len = l.length();
    while (key.length() < len * 3) {
        key += key;
    }
    int lArr[len];
    int rArr[len];
    int kArr[key.length()];
    makeArrayFromString(l, len, lArr);
    makeArrayFromString(r, len, rArr);
    makeArrayFromString(key, key.length(), kArr);

    int firstPass[len];
    fullRoundFunction(lArr, rArr, kArr, len, firstPass);
    int secondPass[len];
    fullRoundFunction(rArr, firstPass, kArr, len, secondPass);
    int thirdPass[len];
    fullRoundFunction(firstPass, secondPass, kArr, len, thirdPass);
    int* final = new int[len*2];
    for(int i = 0; i < len; i++) {
        final[i] = secondPass[i];
        final[i + len] = thirdPass[i];
    }
    return final;
}


int main(int argc, char *argv[]) {
    if(argc != 3) {
        cout << "Incorrect number of arguments\n";
        return EXIT_FAILURE;
    }
    string input = argv[1];
    string key = argv[2];
    if(key.length() == 0) {
        cout << "Empty keys are unnaceptable\n";
        return EXIT_FAILURE;
    }
    int size = (input.length() % 2 == 0) ? input.length() : input.length() + 1;
    cout << "Running Cipher\n";
    int* array = encrypt(input, key);
    cout << "Encrypted Array = ";
    printArray(array, size);

    string location;
    makeStringFromArray(array, size, location);
    ofstream file("output.txt");
    file << location;
    file.close();

    string toDecrypt;
    toDecrypt += location.substr(location.length()/2, location.length() - location.length()/2);
    toDecrypt += location.substr(0, location.length()/2);
    string final;
    string final2;
    array = encrypt(toDecrypt, key);
    makeStringFromArray(array, size, final);
    final2 += final.substr(final.length()/2, final.length() - final.length()/2);
    final2 += final.substr(0, final.length()/2);
    cout << "Original = " << final2 << "\n";

    delete[] array;
    return EXIT_SUCCESS;
}