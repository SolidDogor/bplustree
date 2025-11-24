#pragma once
#include <string>
#include <vector>
#include <random>
#include "bplustree.hpp"

//Uso de Mersenne Twister 64 bits
static std::mt19937_64 rng(std::random_device{}());

//Función para generar un entero aleatorio en [a, b]
inline int randInt(int a, int b) {
    std::uniform_int_distribution<int> dist(a, b);
    return dist(rng);
}

//Listas de nombres para generación aleatoria
static const std::vector<std::string> nombres = {
    "Juan", "Carlos", "Luis", "Pedro", "Miguel",
    "Jose", "Diego", "Alberto", "Mario", "Andres",
    "Daniel", "Jorge", "Ricardo", "Manuel", "Renato",
    "Alejandro", "Fernando", "Sergio", "Rafael", "Gabriel",
    "Lucero", "Maria", "Ana", "Luisa", "Carmen",
    "Isabella", "Valentina", "Camila", "Gabriela",
    "Daniela", "Victoria", "Natalia", "Adriana", "Elena",
    "Juliana", "Paola", "Lorena", "Martha", "Claudia"
};

static const std::vector<std::string> apellidos = {
    "Perez", "Gomez", "Torres", "Garcia", "Ramos",
    "Fernandez", "Diaz", "Cruz", "Herrera", "Lopez",
    "Sanchez", "Castillo", "Ruiz", "Flores", "Vargas",
    "Mendoza", "Jimenez", "Morales", "Silva", "Navarro",
    "Romero", "Alvarez", "Gutierrez", "Ortega", "Castro",
    "Olivos", "Dioses", "Cubas", "Quispe", "Huaman", "Tito",
};

static const std::vector<std::string> ciudades = {
    "Amazonas", "Ancash", "Apurimac", "Arequipa", "Ayacucho",
    "Cajamarca", "Callao", "Cusco", "Huancavelica", "Huanuco",
    "Ica", "Junin", "La Libertad", "Lambayeque", "Lima",
    "Loreto", "Madre de Dios", "Moquegua", "Pasco", "Piura",
    "Puno", "San Martin", "Tacna", "Tumbes", "Ucayali"
};

static const std::vector<std::string> estadosCiviles = {
    "Soltero(a)", "Casado(a)", "Conviviente",
    "Viudo(a)", "Divorciado(a)","Separado(a)"
};

inline Persona* generateRandomPerson(BPlusTree& tree) {
    auto* p = new Persona();

    //DNI entre 0 y 99,999,999
    //En caso de existir ya el DNI se genera otro distinto
    do {
        p->DNI = randInt(10000000, 43001000);
    } while (tree.exists(p->DNI));

    p->nombresApellidos =
        nombres[randInt(0, nombres.size()-1)] + " " +
        apellidos[randInt(0, apellidos.size()-1)];

    p->nacionalidad = "Peruana";

    p->lugarNacimiento = ciudades[randInt(0, ciudades.size()-1)];

    p->direccion = "Calle " + std::to_string(randInt(1, 300));

    p->telefono = "9" + std::to_string(randInt(10000000, 99999999));

    p->correoElectronico = "user" + std::to_string(randInt(10000, 99999)) + "@gmail.com";

    p->estadoCivil = estadosCiviles[randInt(0, estadosCiviles.size()-1)];

    return p;
}

inline void generateNPersonas(BPlusTree& tree, long long N) {
    for (long long i = 0; i < N; i++) {
        Persona* p = generateRandomPerson(tree);
        tree.insert(p->DNI, p);

        //Condicional para mostrar progreso cada 1 millón
        if (i % 1000000 == 0 && i != 0) std::cout << "Insertados: " << i << " registros...\n";
    }
}
