#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
	private:
		int nelem;
		BSNode<T>* root;

	public:
		BSTree(){
		   root=nullptr;
		   nelem=0;
		}

		//Métodos de búsqueda 

		int size() const {
		   return nelem;
		}

		T search(T e) const {
		   return search(root, e)->elem;
		}

		T operator[](T e) const {
		   return search(e);
		}

		//Método de inserción
		
		void insert(T e){
		   root=insert(root, e);
		   nelem++;
		}

		//Método de recorrido

		friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
		   out << "Arbol: ";
		   bst.print_inorder(out, bst.root);
		   out << std::endl;
		   return out;
		}

		//Método de eliminación

		void remove(T e){
		   root=remove(root, e);
		   nelem--;
		}
		
		~BSTree(){delete_cascade(root);}

	
	private:

		//Métodos de búsqueda
		BSNode<T>* search(BSNode<T>* n, T e) const {
		   if (n==nullptr){
		      throw std::runtime_error("Elemento no encontrado");
		   }
		   else if(n->elem<e){return search(n->right, e);}
		   else if(n->elem>e){return search(n->left, e);}
		   else return n;
                }

		//Métodos de inserción

		BSNode<T>* insert(BSNode<T>* n, T e){
		   if (n==nullptr){
                      return new BSNode(e);
                   }
		   if (n->elem==e){
                      throw std::runtime_error("Elemento ya presente");
                   }

                   else if(n->elem<e){n->right=insert(n->right, e);}
                   else {n->left=insert(n->left, e);}
		   return n;
		}

		//Método de recorrido

		void print_inorder(std::ostream &out, BSNode<T>* n) const {
		   if (n!=nullptr){
                      print_inorder(out, n->left);
		      out << n->elem << " ";
		      print_inorder(out, n->right);
                   }
		}

		//Métodos de eliminación

		BSNode<T>* remove(BSNode<T>* n, T e){
		   if (n==nullptr){
                      throw std::runtime_error("No se encuentra lo que se quiere eliminar");
                   }
		   else if(n->elem<e){n->right=remove(n->right, e);}
                   else if(n->elem>e){n->left=remove(n->left, e);}
		   else if(n->left!=nullptr && n->right!=nullptr){
		      n->elem=max(n->left);
		      n->left=remove_max(n->left);
		   }
		      else{
		         n=(n->left!=nullptr)? n->left:n->right;
		      }
		   return n;
		}

		T max (BSNode<T>* n) const {
		   if (n==nullptr){
                      throw std::runtime_error("El árbol debe estar vacío, porque no hay máximo");
                   }
		   else if(n->right!=nullptr){return max(n->right);}
		   return n->elem;
		}

		BSNode<T>* remove_max(BSNode<T>* n){
		   if (n->right==nullptr){
                      return n->left;
                   }
                   n->right=remove_max(n->right);
		   return n;
		}

		void delete_cascade(BSNode<T>* n){
		   if (n==nullptr){
                      delete_cascade(n->left);
		      delete_cascade(n->right);
		      delete n;
                   }
		}

};

#endif
