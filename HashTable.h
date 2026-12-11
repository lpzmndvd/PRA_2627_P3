#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
	int max;
	ListLinked<TableEntry<V>>* table;

    public:
        
	HashTable(int size){
	   table = new ListLinked<TableEntry<V>> [size];
	   n = 0;
	   max = size;
	}

	int capacity() const {
   	   return max;
	}

	int entries () override {
	   return n;
	}

	V operator[](std::string key){
	   return search(key);
	}

	friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
	   for(int i=0; i<th.capacity(); i++){
	      out << "Posición " << i << ":" << th.table[i] << endl;
	   }
	   return out;
	}

	void insert(std::string key, V data) override {
	   TableEntry<V> entry(key, data);
	   int pos = h(key);
	   int idx = table[pos].search(TableEntry<V>(key));
           if(idx != -1){
              throw std::runtime_error("Clave repetida");
           }
	   table[pos].append(entry);
	   n++;
	}

	V search(std::string key) override {
	  int pos = h(key);
          int idx = table[pos].search(TableEntry<V>(key));
          if(idx == -1){
             throw std::runtime_error("No se encuentra la Clave");
          }
          return table[pos].get(idx).value;
	}

	V remove(std::string key) override {
	   int pos = h(key);
	   int idx = table[pos].search(TableEntry<V>(key));
           if(idx == -1){
             throw std::runtime_error("No se encuentra la Clave a eliminar");
           }
	   TableEntry<V> entry = table[pos].remove(idx);
	   return entry.value;
	}

	~HashTable(){
	   delete[] table;
	}

    private:

	int h(std::string key){
	   int suma = 0;
	   for(int i = 0; i < key.size(); i++){
	      suma += int(key.at(i));
	   }
	   return suma%max;
	}
        
};

#endif
