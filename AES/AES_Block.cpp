#include "AES_Block.h"
#include <cmath>
#include <string>
#include <iostream>
#include <iomanip>

string Block::Encrypt(string txt, string key){
    EnterKey(key);
    EnterVal(txt);

    ShowText();

    ShiftRows();
    SubBytes();
    AddRoundKey();
    MixCollumns();
    ShowBlock();
    ShowKey();
    ShowBlock();
    ShowKey();

    for (int i = 0; i < 9; i++)
    {
        SubBytes();
        ShiftRows();
        MixCollumns();
        AddRoundKey();
        ShowBlock();
        ShowKey();
    }

        SubBytes();
        ShiftRows();
        ShowKey();
        AddRoundKey();

    ShowText();

    for(auto temp : block){
        txt = temp;
    }

    return txt;
}

string Block::Decryption(string txt, string key){
    EnterKey(key);
    EnterVal(txt);

    AntiAddRoundKey();
    AntiShiftRows();
    AntiSubBytes();

    for (int i = 0; i < 9; i++)
    {
    AntiAddRoundKey();
    MixCollumns();
    AntiShiftRows();
    AntiSubBytes();
    ShowBlock();
    ShowKey();
    }

    MixCollumns();
    AntiAddRoundKey();
    AntiSubBytes();
    AntiShiftRows();
    ShowKey();
    ShowBlock();
    ShowText();

        for(auto temp : block){
        txt = temp;
    }

    return txt;
}

void Block::EnterKey(string entr_key)
{
    if (entr_key.size() != 16){
        cout << "You entered wrong number of keysymbols!\n";
        exit(1);
    }

    int index = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            key[i][j] = entr_key[index++];
        }
    }
    cout << "YOUR KEY: " << entr_key << endl;
}

void Block::EnterKey()
{
    string b_key;

    cout << "Enter your 128 bit key (16 symbols): " << endl;

    do
    {
        getline(cin, b_key);

        if (b_key.size() != 16)
            cout << "You entered wrong number of keysymbols!\nEnter again: ";

    } while (b_key.size() != 16);

    int index = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            key[i][j] = b_key[index++];
        }
    }
    cout << "YOUR KEY: " << b_key << endl;
}

void Block::EnterVal(string text)
{ // string must be less then 16 symbols

    if (text.size() > 16)
    { // Check if block collect less than 16 chars;
        cerr << "Err. To Block func entered >16 value block!";
        exit(1);
    }

    int index = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            block[i][j] = ((index < text.size()) ? text[index++] : '-');
        }
    }
}

void Block::TechEnterBlock()
{
    block[0][0] = '1';
    block[0][1] = '2';
    block[0][2] = '3';
    block[0][3] = '4';
    block[1][0] = '1';
    block[1][1] = '2';
    block[1][2] = '3';
    block[1][3] = '4';
    block[2][0] = '1';
    block[2][1] = '2';
    block[2][2] = '3';
    block[2][3] = '4';
    block[3][0] = '1';
    block[3][1] = '2';
    block[3][2] = '3';
    block[3][3] = '4';
}

void Block::ShowBlock()
{
    cout << "\nBlock: " << endl;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            // cout.setf(ios::hex);
            // cout << block[i][j] << " ";
            printf("%x |", (unsigned char)block[i][j]);
        }
        cout << endl;
    }
}

void Block::ShowText()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
            printf("%c", block[i][j]);
    }
}

void Block::TechEnterKey()
{
    // for(int j = 0; j < 4; j++){
    //     key[0][j] = '0';
    //     key[1][j] = '1';
    //     key[2][j] = '2';
    //     key[3][j] = '3';
    // }

    key[0][0] = 'a';
    key[0][1] = 'b';
    key[0][2] = 'c';
    key[0][3] = 'd';
    key[1][0] = 'e';
    key[1][1] = 'f';
    key[1][2] = 'g';
    key[1][3] = 'h';
    key[2][0] = 'i';
    key[2][1] = 'j';
    key[2][2] = 'k';
    key[2][3] = 'l';
    key[3][0] = 'm';
    key[3][1] = 'n';
    key[3][2] = 'o';
    key[3][3] = 'p';
}

void Block::ShowKey()
{

    cout << endl;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            printf("%x ", (unsigned char)key[i][j]);
            // cout << key[i][j];
        }
    }
    cout << endl;
}

void Block::SubBytes()
{

    for (int i = 0; i < 4; i++)
    { // we use every element of 16 bytes block
        for (int j = 0; j < 4; j++)
        {
            unsigned char byte = block[i][j]; // create temp char which will keep type of value in it (in hex (16))
            block[i][j] = SBox[byte];         // we use byte value in dec type, so we can find appropriative value in SBox
        }
    }
}

void Block::ShiftRows() // ! works correct but moving RIGHT NOT LEFT !
{

    unsigned char temp[4];
    int n = 0;

    for (int i = 1; i < 4; i++)
    { // start from 1, cause 1-st is stay still

        for (int j = 0; j < 4; j++)
        { // fulling temp array by row`s value
            temp[j] = block[i][j];
        }

        for (int j = 0; j < 4; j++)
        {
            ((j - i) < 0) ? n = (4 - i + j) : n = j - i; // use formula to correctly count row`s moving
            block[i][n] = temp[j];                       // turn left
        }
    }
}

unsigned char gmul(unsigned char b, const unsigned int n) 
{
    unsigned char p = b;

    switch (n)
    {
    case 1:
        return p; // Nothing happens
        break;

    case 2:
        p <<= 1; // move all bytes left on 1 pos
        if (p & 0x80)
            p ^= 0x1b; // XOR with 0x1b
        return p;
        break;

    case 3:
        return gmul(b, 2) ^ b; // Multiplying by 3 is the same as (b * 2) ^ b
        break;

    case 9:
        return gmul(b, 2) ^ gmul(b, 3);  // Multiply by 9 (2^3 + 2^0)
        break;

    case 11:
        return gmul(b, 2) ^ gmul(b, 3) ^ b; // Multiply by 11 (2^3 + 2^1 + 2^0)
        break;

    case 13:
        return gmul(b, 2) ^ gmul(b, 3) ^ gmul(b, 2); // Multiply by 13 (2^3 + 2^2 + 2^0)
        break;

    case 14:
        return gmul(b, 2) ^ gmul(b, 3) ^ gmul(b, 3); // Multiply by 14 (2^3 + 2^2 + 2^1)
        break;

    default:
        cerr << "Wrong static matrix values!" << endl;
        exit(1);
    }
}

// void Block::MixCollumns()
// {
//     unsigned char temp[4][4];

//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < 4; j++) // copy rows
//         {
//             temp[i][j] = block[i][j];
//         }
//     }

//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < 4; j++)
//         {
//             block[j][i] = gmul(temp[j][0], MixCollMatr[i]) ^
//                           gmul(temp[j][1], MixCollMatr[4 + i]) ^
//                           gmul(temp[j][2], MixCollMatr[8 + i]) ^
//                           gmul(temp[j][3], MixCollMatr[12 + i]);
//         }
//     }
// }

void Block::MixCollumns()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            block[i][j] ^= MixCollMatr[j + i * 4];
        }
    }
}

void Block::AddRoundKey()
{
    char newKey[4][4];
    char temp[4];
    static int RconCount = 1;

    // Adding key to our block
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            block[j][i] ^= key[j][i];
        }
    }

    // Doing ShiftLastCollumn of key (+)
    for (int i = 0; i < 4; i++)
        temp[(i == 0) ? 3 : (i - 1)] = key[i][3];

    // Use S-box to rewrite last column (+)

    for (int i = 0; i < 4; i++)
    {
        unsigned char byte = temp[i]; // create temp char which will keep value in it (in hex (16))
        temp[i] = SBox[byte];

        newKey[i][0] = key[i][0] ^ temp[i] ^ ((i == 0) ? Rcon_upper[RconCount++] : 0x00);
        // Using first column of old key, Sboxed collumn and Rcon matrix to create first collumn of new key
    }
    cout << "Rcon_upper: " << Rcon_upper[RconCount] << " RconCount: " << RconCount << endl;

    // Adding other collumns to new key by simple XOR operation with old key collumns and first key new collumn
    for (int i = 1; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            newKey[j][i] = newKey[j][i - 1] ^ key[j][i];
        }
    }

    // Replace all old key with new
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            key[i][j] = newKey[i][j];
        }
    }
}

void Block::AddCipherKey()
{ // just mix original key and block
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            block[j][i] ^= key[j][i];
        }
    }
}

//------------------------------------------------------------------------------Decryption---------------
void Block::SetEnctryptedKey() //
{
    for (int i = 0; i < 12; i++)
        AddRoundKey();
}

void Block::AntiAddRoundKey()
{
    char temp[4];
    char newKey[4][4];

    static int AntiRconCount = 11;

    // finding last 3 key rows of previous key

    for (int i = 3; i > 0; i--)
    { // revercing last 3 key rows
        for (int j = 0; j < 4; j++)
        {
            newKey[j][i] = key[j][i] ^ key[j][i - 1];
        }
    }

    //-------working with first row of new(prevoius) key--------
    // Doing ShiftLastCollumn (+)

    for (int i = 0; i < 4; i++)
    {
        temp[(i == 0) ? 3 : (i - 1)] = newKey[i][3];
    }

    // finding first row of previous key

    for (int i = 0; i < 4; i++)
    {
        unsigned char byte = temp[i]; // create temp char which will keep value in it (in hex (16))
        temp[i] = SBox[byte];

        newKey[i][0] = temp[i] ^ key[i][0] ^ ((i == 0) ? Rcon_upper[AntiRconCount--] : 0x00);
    }

    cout << "AntiRcon_upper[--]: " << Rcon_upper[AntiRconCount] << " AntiRconCount: " << AntiRconCount << endl;

    // Replace all old key with new
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            key[i][j] = newKey[i][j];
        }
    }

    // After renew our key, we add this to our block
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            block[j][i] ^= key[j][i];
        }
    }
}

// void Block::AntiMixCollumns()
// {
//     unsigned char temp[4][4];

//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < 4; j++) // copy rows'
//         {
//             temp[i][j] = block[i][j];
//         }
//     }

//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < 4; j++)
//         {
//             block[j][i] = gmul(temp[j][0], AntiMixCollMatr[i]) ^
//                           gmul(temp[j][1], AntiMixCollMatr[4 + i]) ^
//                           gmul(temp[j][2], AntiMixCollMatr[8 + i]) ^
//                           gmul(temp[j][3], AntiMixCollMatr[12 + i]);
//         }
//     }
// }

void Block::AntiShiftRows()
{
    unsigned char temp[4];
    int n = 0;

    for (int i = 1; i < 4; i++)
    { // start from 1, cause 1-st is stay still

        for (int j = 0; j < 4; j++)
        { // fulling temp array by row`s value
            temp[j] = block[i][j];
        }

        for (int j = 0; j < 4; j++)
        {
            ((j + i) > 3) ? n = abs(4 - i - j) : n = j + i; // use formula to correctly count row`s moving
            block[i][n] = temp[j];                          // turn left
        }
    }
}

void Block::AntiSubBytes()
{
    for (int i = 0; i < 4; i++)
    { // we use every element of 16 bytes block
        for (int j = 0; j < 4; j++)
        {
            unsigned char byte = block[i][j]; // create temp char which will keep type of value in it (in hex (16))
            block[i][j] = revSBox[byte];      // we use byte value in dec type, so we can find appropriative value in SBox
        }
    }
}