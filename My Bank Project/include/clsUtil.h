#pragma once
#include <ctime>
#include <random>
#include <string>
#include <iomanip>
class clsUtil
{
    
public:

    enum enChar{lowerCase=1, upperCase=2, digit=3, specialChar=4, mixChar=5};

    static int randomNumber(int min, int max) 
    {
        // rand() % (max - min + 1) generates a number from 0 to the size of the range.
        // Adding 'min' shifts that range up to start at your minimum limit.
        int randNum = rand() % (max - min + 1) + min;
        return randNum;
    }

    static char getRandomChar(enChar enchar)
    {
        switch (enchar)
        {
        case enChar::upperCase:
            return char(randomNumber(65, 90));
        case enChar::lowerCase:
            return char(randomNumber(97, 122));
        case enChar::digit:
            return char(randomNumber(48, 57));
        case enChar::specialChar:
            return char(randomNumber(32, 47));
        default:
            return getRandomChar((enChar)randomNumber(1, 3));
        }
    }

    static void swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

    static void shuffleArray(int arr[], int length) {
        // Loop backwards from the last element down to the second element
        for (int i = length - 1; i > 0; i--) {
            // Pick a random index from 0 to i
            int randomIndex = randomNumber(0, i);

            // Swap the current element with the randomly chosen element
            swap(arr[i], arr[randomIndex]);
        }
    }

    static string NumberToText(int Number)
    {
        if (Number == 0)
        {
            return "";
        }

        if (Number >= 1 && Number <= 19)
        {
            string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
        "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
          "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

            return  arr[Number] + " ";

        }

        if (Number >= 20 && Number <= 99)
        {
            string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
            return  arr[Number / 10] + " " + NumberToText(Number % 10);
        }

        if (Number >= 100 && Number <= 199)
        {
            return  "One Hundred " + NumberToText(Number % 100);
        }

        if (Number >= 200 && Number <= 999)
        {
            return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
        }

        if (Number >= 1000 && Number <= 1999)
        {
            return  "One Thousand " + NumberToText(Number % 1000);
        }

        if (Number >= 2000 && Number <= 999999)
        {
            return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
        }

        if (Number >= 1000000 && Number <= 1999999)
        {
            return  "One Million " + NumberToText(Number % 1000000);
        }

        if (Number >= 2000000 && Number <= 999999999)
        {
            return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
        }

        if (Number >= 1000000000 && Number <= 1999999999)
        {
            return  "One Billion " + NumberToText(Number % 1000000000);
        }
        else
        {
            return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
        }


    }

    static string getStringDate()
    {
        time_t t = time(0);
        tm* date = localtime(&t);

        return to_string(date->tm_mday)+ "/" + to_string(date->tm_mon + 1) + "/" + to_string(date->tm_year + 1900);
    }

    static string  EncryptText(string Text, short EncryptionKey = 2)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] + EncryptionKey);

        }

        return Text;

    }

    static string  DecryptText(string Text, short EncryptionKey = 2)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] - EncryptionKey);

        }
        return Text;

    }
};

