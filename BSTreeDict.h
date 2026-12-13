#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
	    BSTree<TableEntry<V>>* tree;

    public:
	    //Método constructor

	    BSTreeDict(){
	       tree = new BSTree<TableEntry<V>>();
	    }

	    //Método de insercción

	    void insert(std::string key, V data) override {
               TableEntry<V> entry(key, data);
	       tree->insert(entry);
	    }

	    int entries() override{
	       return tree->size();
	    }

	    //Métodos de búsqueda
            
	    V search(std::string key) override {
	       return tree->search(TableEntry<V>(key)).value;
	    }

	    V operator[](std::string key){
	       return search(key);
	    }
	    
	    //Métodos eliminadores

            V remove(std::string key) override {
               V valor=search(key);
	       tree->remove(TableEntry<V>(key));
	       return valor;
	    }

	    ~BSTreeDict(){
               delete tree;
            }

	    friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
	    	out << *(bs.tree);
		return out;
	    }

};

#endif
