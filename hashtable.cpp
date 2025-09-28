#include<iostream>
#include<fstream>
#include<sstream>
#include<math.h>
#include<iomanip>
#include<list>
#include "hashtable.h"
#include <vector>
#include <iterator>

using namespace std;

Translation::Translation(string meanings, string language) {
    this->language = language;
    addMeaning(meanings);//add meanings to translation
}

void Translation::addMeaning(string newMeanings) {
    stringstream ss(newMeanings);
    string meaning;
    bool exist = false;//paramenter to check if meaning exists

    while (getline(ss, meaning, ';')) {
        //check if meaning already exists
        if (find(meanings.begin(), meanings.end(), meaning) == meanings.end()) {
            for (int i= 0; i<meanings.size();i++){
                if (meanings[i]==meaning){
                    exist = true;
                }
            }
            if (!exist){
                meanings.push_back(meaning);//if meaning doesnt exists add it
            }
        }
    }

}


//display function
void Translation::display() {
    cout << setw(8) << left << this->language << ":  ";
    for (int i = 0; i < meanings.size(); ++i) {
        cout << meanings[i];//display each meaning 
        if (i != meanings.size() - 1) {
            cout << ";";//separate meanings by comma
        }
    }
    cout << endl;
}

Entry::Entry(string word, string meanings, string language) {
    this->word = word;//set word
    Translation t(meanings, language);
    translations.push_back(t);//add translation
    deleted = false;
}

void Entry::addTranslation(string newMeanings, string language) {
    for (int i = 0; i < translations.size(); ++i) {
    if (translations[i].language == language) {
        translations[i].addMeaning(newMeanings);//add new meaning
        return;
     }
    }
    Translation t(newMeanings, language);
    translations.push_back(t);//add new translation
}

void Entry::print() {
    for (int i = 0; i < translations.size(); i++) {
        this->translations[i].display();//call display function to print
    }
}

HashTable:: HashTable(int capacity){
    buckets = new Entry*[capacity];		
	for(int i=0; i<capacity; i++)
		buckets[i] = nullptr;//initialise buckets

    //initialize elements 
	this->capacity = capacity;
	this->size = 0;
	this->collisions = 0;
}

unsigned long HashTable::hashCode(string word){
    //calculate hash code for the words(polynomia hashing)
    unsigned long hash = 0;
    for (char c : word) {
        hash = (hash * 31) + c; 
    }
    return hash % capacity;
}

unsigned int HashTable::getSize(){
    return size;//return size 
}

unsigned int HashTable::getCollisions(){
    return collisions;//return number of collisions
}

void HashTable::import(string path){
    ifstream file(path);//open file
    if (!file.is_open()) {
        cerr << "Error: Unable to open file." << endl;
        return;
    }
    string language;
    getline(file, language); // Read the language from the first line

    string line;
    int wordCount = 0;//paramenter to keep the number of words
    while (getline(file, line)) {
        stringstream ss(line);
        string word, meanings;
        getline(ss, word, ':');//read word
        getline(ss, meanings);//read meanins
        insert(word, meanings, language);//add word
        wordCount++;//increase word count
    }
    file.close();

    cout<<wordCount<<" "<<language<<" words have been imported successfully"<<endl;
}

void HashTable::addWord(string word, string meanings, string language){
    unsigned long index = hashCode(word);
    unsigned int i = 1; // collision resolution attempt
    while (buckets[index] != nullptr && buckets[index]->word != word) {
        index = (index + i * i) % capacity; // quadratic probing
        collisions++;
        i++;
    }
    if (buckets[index] == nullptr) {
        buckets[index] = new Entry(word, meanings, language);
        size++;
        cout << "New word has been added to the Dictionary." << endl;
    } else {
        buckets[index]->addTranslation(meanings, language);
        cout << "Translations added to an existing word in the Dictionary." << endl;
    }
}

void HashTable::delWord(string word){
    for (char& c : word) {
        c = tolower(c);//convert word to lowercase
    }
    unsigned long index = hashCode(word);

    // Search for word in hash table
    while (buckets[index] != nullptr && buckets[index]->word != word) {
        index = (index + 1) % capacity;
    }

    if (buckets[index] == nullptr) {
        cout << "Word not found in the Dictionary." << endl;
        return;
    }

    delete buckets[index];//delete entry
    buckets[index] = nullptr;
    size--;
    cout << word << " has been successfully deleted from the Dictionary." << endl;
}

void HashTable::insert(string word, string meanings,string language){
    for (char& c : word) {
        c = tolower(c);//convert word to lowercase
    }

    unsigned long index = hashCode(word);
    unsigned int i = 1; // collision resolution attempt
    if (buckets[index] == nullptr) {
        buckets[index] = new Entry(word, meanings, language);
        size++;
    }
    else {
        collisions++;
        do {
            if (buckets[index]->word == word) {
                buckets[index]->addTranslation(meanings, language);
                return;
            }
            index = (index + i * i) % capacity; // quadratic probing
            collisions++;
            i++;
        }while(buckets[index] != nullptr);
    
    buckets[index] = new Entry(word, meanings, language);
    size++;
    }
}


void HashTable::delTranslation(string word, string language){
    for (char& c : word) {
        c = tolower(c);//convert word to lowercase
    }
   unsigned long index = hashCode(word);

    while (buckets[index] != nullptr) {
        if (buckets[index]->word == word) {
            for (auto& translation : buckets[index]->translations) {
                if (language.empty() || translation.language == language) {
                    translation.meanings.clear();
                    
                    // Check if all meanings are cleared
                    bool allMeaningsCleared = true;
                    for (const auto& trans : buckets[index]->translations) {
                        if (!trans.meanings.empty()) {
                            allMeaningsCleared = false;
                            break;
                        }
                    }
                    
                    // If all meanings are cleared, delete the entire translation
                    if (allMeaningsCleared) {
                        buckets[index]->translations.clear();
                    }
                    
                    cout << "Translation has been successfully deleted from the dictionary." << endl;
                    return;
                }
            }
            cout << "Translation not found for the specified language." << endl;
            return;
        }
        index = (index + 1) % capacity;
    }

    cout << "Word not found in the Dictionary." << endl;
}

void HashTable::delMeaning(string word, string meaning, string language){
    for (char& c : word) {
        c = tolower(c);//convert word to lowercase
    }
    unsigned long index = hashCode(word);
    
    while (buckets[index] != nullptr) {
        if (buckets[index]->word == word) {
            for (int i = 0; i < buckets[index]->translations.size(); ++i) {
                if (buckets[index]->translations[i].language == language) {
                    vector<string>& meanings = buckets[index]->translations[i].meanings;
                    for (int j = 0; j < meanings.size(); ++j) {
                        if (meanings[j] == meaning) {
                            meanings.erase(meanings.begin() + j);
                            if (meanings.empty()) {
                                delTranslation(word, language);//delete translation
                            }
                            cout << "Meaning has been successfully deleted from the Translation" << endl;
                            return;
                        }
                    }
                    cout << "Word/Meaning not found!" << endl;
                    return;
                }
            }
        }
        index = (index + 1) % capacity;
    }
    
    cout << "Word/Meaning not found!" << endl;
}

void HashTable::exportData(string language, string filePath) {
    ofstream file(filePath);//open file
    if (!file.is_open()) {
        cerr << "Error: Unable to open file for writing." << endl;
        return;
    }

    file << language << endl; // Write language header

    int exportedRecords = 0;//parameter to find amount of words exported
    for (int i = 0; i < capacity; ++i) {
        if (buckets[i] != nullptr) {
            file << buckets[i]->word << ":";
            exportedRecords++;
            for (int j = 0; j < buckets[i]->translations.size(); j++) {
                if (buckets[i]->translations[j].language == language) {
                     for (int k = 0; k < buckets[i]->translations[j].meanings.size(); ++k) {
                        
                        file << buckets[i]->translations[j].meanings[k];//display each meaning 
                        if (k != buckets[i]->translations[j].meanings.size() - 1) {
                        file << ";";//separate meanings by comma
                        }
                     }
                }
                break;
            }
            file << endl;
        }
    }

            
    file.close();
    cout << exportedRecords << " records have been successfully exported to " << filePath << endl;
}

void HashTable::find(string word){
    for (char& c : word) {
        c = tolower(c);//convert word to lowercase
    }

    unsigned long hash = hashCode(word);
    unsigned long index = hash % capacity;
    unsigned int comparisons = 0;//check for number of coparisons

    while (buckets[index] != nullptr) {
        comparisons++;
        if (buckets[index]->word == word && !buckets[index]->deleted) {//find word and print confirmed
            cout << word << " found in the Dictionary after " << comparisons << " comparisons." << endl;
            buckets[index]->print();
            return;
        }
        index = (index + 1) % capacity;
    }
    cout << word << " not found in the Dictionary." << endl;
    
}


HashTable::~HashTable(){
     for (int i = 0; i < capacity; ++i) {
        delete buckets[i];//delete each entry
    }
    delete[] buckets;//delete array
}