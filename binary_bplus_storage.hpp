#pragma once
#include <fstream>
#include <string>
#include <iostream>
#include "bplustree.hpp"

// Escribe un string como:
// [int: length][bytes...]
inline void writeString(std::ofstream& out, const std::string& s) {
    int len = (int)s.size();
    out.write(reinterpret_cast<char*>(&len), sizeof(int));
    out.write(s.data(), len);
}

inline std::string readString(std::ifstream& in) {
    int len;
    in.read(reinterpret_cast<char*>(&len), sizeof(int));
    if (!in || len < 0) {
        //Lectura inválida, devolvemos string vacío
        return {};
    }
    std::string s(len, '\0');
    in.read(&s[0], len);
    return s;
}

inline void writePersonaBin(std::ofstream& out, const Persona* p) {
    out.write(reinterpret_cast<const char*>(&p->DNI), sizeof(int));
    writeString(out, p->nombresApellidos);
    writeString(out, p->nacionalidad);
    writeString(out, p->lugarNacimiento);
    writeString(out, p->direccion);
    writeString(out, p->telefono);
    writeString(out, p->correoElectronico);
    writeString(out, p->estadoCivil);
}

inline Persona* readPersonaBin(std::ifstream& in) {
    int dni;
    if (!in.read(reinterpret_cast<char*>(&dni), sizeof(int)))
        return nullptr; //No hay más registros o error

    auto* p = new Persona();
    p->DNI = dni;

    p->nombresApellidos  = readString(in);
    p->nacionalidad      = readString(in);
    p->lugarNacimiento   = readString(in);
    p->direccion         = readString(in);
    p->telefono          = readString(in);
    p->correoElectronico = readString(in);
    p->estadoCivil       = readString(in);

    return p;
}

//Guardar el B+ Tree completo recorriendo las hojas
inline void saveTreeToBin(const BPlusTree& tree, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    if (!out) {
        std::cerr << "ERROR: No se pudo abrir " << filename << " para guardar.\n";
        return;
    }

    Node* curr = tree.getRoot();
    std::size_t count = 0;

    if (!curr) {
        //Árbol vacío, no hay nada que guardar
        std::cout << "Guardados 0 registros en " << filename << " (arbol vacio)\n";
        return;
    }

    //Obtener la hoja más a la izquierda
    while (!curr->leaf)
        curr = curr->children[0];

    //Recorrer hojas
    while (curr) {
        for (int i = 0; i < curr->n; i++) {
            Persona* p = curr->values[i];
            if (p) {
                writePersonaBin(out, p);
                ++count;
            }
        }
        curr = curr->next;
    }

    out.flush();
    std::cout << "Guardados " << count << " registros en " << filename << "\n";
}

//Cargar el B+ Tree completo desde un archivo binario
inline void loadTreeFromBin(BPlusTree& tree, const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) {
        std::cout << "Archivo " << filename << " no existe. Se inicia con arbol vacio.\n";
        return;
    }

    std::size_t count = 0;

    while (true) {
        Persona* p = readPersonaBin(in);
        if (!p) break; //Fin del archivo o error de lectura
        tree.insert(p->DNI, p);
        ++count;
    }

    std::cout << "Cargados " << count << " registros desde " << filename << "\n";
}
