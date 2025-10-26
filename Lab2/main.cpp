#include <iostream>
#include <bitset>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// Длина строки
short len(string str) {
    short cout = 0;
    for (char ch : str) cout++;
    return cout;
}

// Функция для перевода строки в бинарный вид (8 битов)
string string_to_binary(const string& text) {
    string binary;
    for (char c : text) {
        binary += bitset<8>(c).to_string();
    }
    return binary;
}

// Функция для обратного перевода из бинарного вида в строку
string binary_to_string(const string& binary) {
    string text;
    for (size_t i = 0; i < binary.length(); i += 8) {
        bitset<8> bits(binary.substr(i, 8));
        text += char(bits.to_ulong());
    }
    return text;
}

// Перевод двоичного числа в десятичную СС
int binaryToDecimal(int binaryNumber) {
    int decimalNumber = 0;
    int power = 0;

    while (binaryNumber != 0) {
        int remainder = binaryNumber % 10;
        decimalNumber += remainder * pow(2, power);
        power++;
        binaryNumber /= 10;
    }

    return decimalNumber;
}

// Перевод числа из десятичной СС в бинарную
string decimalToBinary(int decimalNumber) {
    vector<int> binaryDigits;

    if (decimalNumber == 0) {
        binaryDigits.push_back(0);
    }

    while (decimalNumber > 0) {
        binaryDigits.insert(binaryDigits.begin(), decimalNumber % 2);
        decimalNumber /= 2;
    }
    string answer = "";
    for (int i : binaryDigits) {
        answer += to_string(i);
    }
    while (len(answer) < 4) answer = "0" + answer;
    return answer;
}

// Генерация вектора из 8 раундовых ключей из строки ключа
vector<string> key_gen(string& key_str) {
    string full_key = "";
    short count = 0;
    while (len(full_key) != 32) {
        full_key += key_str[count];
        count++;
        if (count == len(key_str)) count = 0;
    }
    vector<string> keys;
    string buff = "";
    for (short i = 0; i < 32; i++) {
        buff += full_key[i];
        if (len(buff) == 4) {
            buff = string_to_binary(buff);
            keys.push_back(buff);
            buff = "";
        }
    }
    return keys;
}

// Расстановка ключей по раундам
vector<string> key_normalize(vector<string>& keys) {
    vector<string> rounds;
    short count = 0;
    while (size(rounds) != 24) {
        rounds.push_back(keys[count]);
        count++;
        if (count == 8) count = 0;
    }
    for (short i = 7; i >= 0; i--) {
        rounds.push_back(keys[i]);
    }
    return rounds;
}

// Xor двух строк
string xr(string& str1, string& str2) {
    string result = "";
    for (short i = 0; i < len(str1); i++) {
        if (str1[i] == str2[i]) result += "0";
        else result += "1";
    }
    return result;
}

// Таблица замены
vector<vector<int>> table = { 
    {4, 14, 5, 7, 6, 4, 13, 1},
    {10, 11, 8, 13, 12, 11, 11, 15},
    {9, 4, 1, 10, 7, 10, 4, 13},
    {2, 12, 13, 1, 1, 0, 1, 0},
    {13, 6, 10, 0, 5, 7, 3, 5},
    {8, 13, 3, 8, 15, 2, 15, 7},
    {0, 15, 4, 9, 13, 1, 5, 10},
    {14, 10, 2, 15, 8, 13, 9, 4},
    {6, 2, 14, 14, 4, 3, 0, 9},
    {11, 3, 15, 4, 10, 6, 10, 2},
    {1, 8, 12, 6, 9, 8, 14, 3},
    {12, 1, 7, 12, 14, 5, 7, 14},
    {7, 0, 6, 11, 0, 9, 6, 6},
    {15, 7, 0, 2, 3, 12, 8, 11},
    {5, 5, 9, 5, 11, 15, 2, 8},
    {3, 9, 11, 3, 2, 14, 12, 12} };

// Подстановка
string change(string& inp){
    vector<int> nums;
    string buff = "";
    for (short i = 0; i < len(inp); i++) {
        buff += inp[i];
        if (len(buff) == 4) {
            nums.push_back(binaryToDecimal(stoi(buff)));
            buff = "";
        }
    }

    for (short i = 0; i < size(nums); i++) {
        buff += decimalToBinary(table[nums[i]][i]);
    }
    return buff;
}

// Сдвиг на 11 влево
string shift(string& inp) {
    string buff = "";
    for (short i = 0; i < 11; i++) {
        buff += inp[i];
    }
    
    string answer = "";
    for (short i = 11; i < len(inp); i++) {
        answer += inp[i];
    }
    answer += buff;
    return answer;
}

// Разбиение сообщения на блоки по 64 бита
vector<string> normalize_message(string mes){
    short count = 0;
    string buff = "";
    vector<string> blocks;
    for (short i = 0; i < len(mes); i++) {
        buff += mes[i];
        count++;
        if (count == 8) {
            blocks.push_back(buff);
            count = 0;
            buff = "";
        }
        else if (i == len(mes) - 1) {
            blocks.push_back(buff);
        }
    }

    for (short i = 0; i < size(blocks); i++) {
        blocks[i] = string_to_binary(blocks[i]);
        if (len(blocks[i]) < 64) {
            while (len(blocks[i]) != 64) blocks[i] = "00000000" + blocks[i];
        }
    }
    return blocks;
}

string add_key(string str, string key) {
    int a = binaryToDecimal(stoi(str));
    int b = binaryToDecimal(stoi(key));
    int c = ((a + b) % int(pow(2, 32)));
    string d = decimalToBinary(c);
    while (len(d) != 32) d = "0" + d;
    return d;
}

int main() {
    setlocale(LC_ALL, "RU");
    // Определение аргументов
    string key = "крipt0гr@фия";
    string mes;
    cout << "Введите сообщение: ";
    cin >> mes;

    // Генерация ключей
    vector<string> key_v = key_gen(key);
    vector<string> keys = key_normalize(key_v);

    vector<string> blocks = normalize_message(mes);
    
    string answer = "";
    string mеs = "";
    for (string str : blocks) {
        string n1 = "", n2 = "";
        for (short i = 0; i < 64; i++) {
            if (i < 32) n1 += str[i];
            else n2 += str[i];
        }
        string temp;
        for (short round = 0; round < 32; round++) {
            // Сумма с раундовым ключом
            temp = xr(n2, keys[round]);

            // Подстановка 
            temp = change(temp);

            // Сдвиг
            temp = shift(temp);
            
            // Xor с левой частью
            temp = xr(n1, temp);

            n1 = n2;
            n2 = temp;
        }
        answer += n1 + n2;

        for (short round = 0; round < 32; round++) {
            // Сумма с раундовым ключом
            temp = xr(n2, keys[31 - round]);

            // Подстановка 
            temp = change(temp);

            // Сдвиг
            temp = shift(temp);

            // Xor с левой частью
            temp = xr(n1, temp);

            n1 = n2;
            n2 = temp;
        }
        mеs += n1 + n2;
    }
    mеs = binary_to_string(mеs);
    cout << "Закрытый текст: " << answer << endl;
    cout << "Результат расшифрования: " << mes;
}