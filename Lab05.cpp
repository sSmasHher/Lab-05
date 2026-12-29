/**************************************
 * Автор:   Полудинцев Никита         *
 * Задание: Строки, векторы и словари *
 * Вариант: 23                        *
 *************************************/

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

int main() {
  const int maxRecordCount = 100;
  const int maxValue = 1000;
  const size_t maxKeyLength = 40;
  const size_t maxFieldLength = 200;
  string part;

  getline(cin, part);
  if (part == "A") {
    string text, word, result;
    bool hasDigit;
    istringstream words;

    if (!getline(cin, text) || text.size() > maxFieldLength) {
      cout << "INVALID\n";
      return 1;
    }
    for (size_t charIndex = 0; charIndex < text.size(); ++charIndex) {
      if (text[charIndex] < ' ' || text[charIndex] > '~') {
        cout << "INVALID\n";
        return 1;
      }
    }
    words.str(text);

    while (words >> word) {
      hasDigit = false;
      for (size_t charIndex = 0; charIndex < word.size(); ++charIndex) {
        if (word[charIndex] >= '0' && word[charIndex] <= '9') {
          hasDigit = true;
        }
      }
      if (hasDigit) {
        if (!result.empty()) {
          result += " ";
        }
        result += word;
      }
    }

    if (result.empty()) {
      cout << "EMPTY\n";
    } else {
      cout << result << endl;
    }
  } else if (part == "B") {
    vector<int> values;
    int valueCount, value;
    ostringstream result;

    cin >> valueCount;
    if (!cin || (!cin.eof() && !isspace(cin.peek())) || valueCount < 0 || valueCount > maxRecordCount) {
      cout << "INVALID\n";
      return 1;
    }
    for (int valueIndex = 0; valueIndex < valueCount; ++valueIndex) {
      cin >> value;
      if (!cin || (!cin.eof() && !isspace(cin.peek())) || value < -maxValue || value > maxValue) {
        cout << "INVALID\n";
        return 1;
      }
      values.push_back(value);
    }

    sort(values.rbegin(), values.rend());

    if (values.empty()) {
      cout << "EMPTY\n";
    } else {
      for (size_t valueIndex = 0; valueIndex < values.size(); ++valueIndex) {
        if (valueIndex != 0) {
          result << " ";
        }
        result << values[valueIndex];
      }
      cout << result.str() << endl;
    }
  } else if (part == "C") {
    map<string, int> values;
    string key, countText, pairText;
    istringstream countInput, pairInput;
    char extraSymbol;
    int pairCount, value, positiveCount = 0;
    map<string, int>::iterator valueIterator;

    getline(cin, countText);
    countInput.str(countText);
    if (!(countInput >> pairCount) || (countInput >> extraSymbol)
      || pairCount < 0 || pairCount > maxRecordCount) {
      cout << "INVALID\n";
      return 1;
    }
    for (int pairIndex = 0; pairIndex < pairCount; ++pairIndex) {
      if (!getline(cin, pairText)) {
        cout << "INVALID\n";
        return 1;
      }
      pairInput.clear();
      pairInput.str(pairText);
      if (!(pairInput >> key >> value) || (pairInput >> extraSymbol)
        || key.size() > maxKeyLength || value < -maxValue || value > maxValue) {
        cout << "INVALID\n";
        return 1;
      }
      for (size_t charIndex = 0; charIndex < key.size(); ++charIndex) {
        if (key[charIndex] <= ' ' || key[charIndex] > '~') {
          cout << "INVALID\n";
          return 1;
        }
      }
      values[key] = value;
    }

    for (valueIterator = values.begin(); valueIterator != values.end(); ++valueIterator) {
      if (valueIterator->second > 0) {
        ++positiveCount;
      }
    }

    cout << positiveCount << endl;
  } else if (part == "D") {
    vector<map<string, string>> messages;
    map<string, int> wordCounts;
    vector<string> resultLines;
    map<string, int>::iterator wordIterator;
    istringstream words;
    int recordCount;
    string sender, message, word, countText;
    istringstream countInput;
    char extraSymbol;
    map<string, string> record;

    getline(cin, countText);
    countInput.str(countText);
    if (!(countInput >> recordCount) || (countInput >> extraSymbol)
      || recordCount < 0 || recordCount > maxRecordCount) {
      cout << "INVALID\n";
      return 1;
    }
    for (int recordIndex = 0; recordIndex < recordCount; ++recordIndex) {
      if (!getline(cin, sender) || !getline(cin, message)) {
        cout << "INVALID\n";
        return 1;
      }
      if (sender.empty() || message.empty() || sender.size() > maxFieldLength
        || message.size() > maxFieldLength || sender.front() == ' ' || sender.back() == ' '
        || message.front() == ' ' || message.back() == ' ') {
        cout << "INVALID\n";
        return 1;
      }
      for (size_t charIndex = 0; charIndex < sender.size(); ++charIndex) {
        if (sender[charIndex] < ' ' || sender[charIndex] > '~') {
          cout << "INVALID\n";
          return 1;
        }
      }
      for (size_t charIndex = 0; charIndex < message.size(); ++charIndex) {
        if (message[charIndex] != ' '
          && (message[charIndex] < 'a' || message[charIndex] > 'z')) {
          cout << "INVALID\n";
          return 1;
        }
      }

      record["sender"] = sender;
      record["text"] = message;
      messages.push_back(record);
    }

    for (size_t recordIndex = 0; recordIndex < messages.size(); ++recordIndex) {
      words.clear();
      words.str(messages[recordIndex].at("text"));
      while (words >> word) {
        ++wordCounts[word];
      }
    }
    // The ordered map stores the words in the required alphabetical order.
    for (wordIterator = wordCounts.begin(); wordIterator != wordCounts.end(); ++wordIterator) {
      resultLines.push_back(wordIterator->first + " " + to_string(wordIterator->second));
    }

    if (resultLines.empty()) {
      cout << "EMPTY\n";
    } else {
      for (size_t lineIndex = 0; lineIndex < resultLines.size(); ++lineIndex) {
        cout << resultLines[lineIndex] << endl;
      }
    }
  } else {
    cout << "INVALID\n";
    return 1;
  }

  return 0;
}

