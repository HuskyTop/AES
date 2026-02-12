#include <iostream>
#include <string>

#include "AES_Block.cpp"

using namespace std;

void StartChyphr(string value, Block b)
{
    // b.EnterKey();

    // make simple check for empty text
    //--------------------------
    do
    {
        cout << "Enter your text: ";
        getline(cin, value);

        if (value.size() == 0)
            cerr << "Your text is empty!" << endl;

    } while (value.size() == 0);
    //-----------------------
    b.TechEnterKey();
    // Entering values and start to doing magic
    string temp;

    for (int k = 0; k < value.size(); k += 16)
    { // counting how much times we would fill the block

        cout << "--Iteration(Encryption)--" << endl;
        temp = value.substr(k, 16);
        b.EnterVal(temp); // entering any string lover 16 chars

        b.ShiftRows();
        b.SubBytes();
        b.AddRoundKey();
        b.MixCollumns();
        b.ShowBlock();
        b.ShowKey();
        b.ShowBlock();
        b.ShowKey();

        for (int i = 0; i < 9; i++)
        {
            b.SubBytes();
            b.ShiftRows();
            b.MixCollumns();
            b.AddRoundKey();
            b.ShowBlock();
            b.ShowKey();
        }
        b.SubBytes();
        b.ShiftRows();
        b.ShowKey();
        b.AddRoundKey();

        // b.ShowBlock();
        // b.ShowKey();
    }

    for (int k = 0; k < value.size(); k += 16)
    { // counting how much times we would fill the block

        cout << "--Iteration(Decoding)--" << endl;
        // temp = value.substr(k, 16);
        // b.EnterVal(temp); // entering any string lover 16 chars

        b.AntiAddRoundKey();
        b.AntiShiftRows();
        b.AntiSubBytes();

        for (int i = 0; i < 9; i++)
        {
            b.AntiAddRoundKey();
            b.MixCollumns();
            b.AntiShiftRows();
            b.AntiSubBytes();
            b.ShowBlock();
            b.ShowKey();
        }

        b.MixCollumns();
        b.AntiAddRoundKey();
        b.AntiSubBytes();
        b.AntiShiftRows();
        b.ShowKey();
        b.ShowBlock();
        

        // // b.ShowBlock();
        // b.AntiShiftRows();
        // // b.ShowBlock();
        // b.AntiSubBytes();
        // b.ShowBlock();
        // // // b.SetEnctryptedKey();
        // // b.ShowKey();


        // b.ShowBlock();
        // b.ShowKey();
        b.ShowText();
    }
}

int main(int argc, char const *argv[])
{

    Block b1;
    string res1;
    string val1;
    StartChyphr(val1, b1);

    // res1 = b1.Encrypt("kolba", "1234567890123456");
    // cout << "\n------\n" << res1 << "------\n";
    // val1 = b1.Decryption(res1, "1234567890123456");
    // cout << val1;
    // b1.TechEnterBlock();
    // b1.ShowBlock();
    // b1.SubBytes();
    // b1.ShowBlock();
    // b1.ShiftRows();
    // b1.ShowBlock();
    // b1.MixCollumns();
    // b1.ShowBlock();

    // string key;
    // b1.EnterKey();
    // b1.ShowKey();
    // b1.AddRoundKey();
    // b1.ShowKey();
    // b1.AddRoundKey();
    // b1.ShowKey();
    // b1.AddRoundKey();
    // b1.ShowKey();

    // b1.ShowKey();
    return 0;
}
