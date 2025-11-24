#include <iostream>
#include "bplustree.hpp"                //Incluir la definición de BPlusTree y Persona
#include "binary_bplus_storage.hpp"     //Incluir funciones de almacenamiento
#include "datagenerator.hpp"            //Incluir generador de datos aleatorios
#include "utils.hpp"                    //Incluir utilidades de tiempo

void displayMenu() {
    std::cout << "--------------------------------------\n";
    std::cout << "\t\tB+ TREE MENU\n";
    std::cout << "--------------------------------------\n";
    std::cout << "[1] Insertar persona manual\n";
    std::cout << "[2] Buscar persona (por DNI)\n";
    std::cout << "[3] Eliminar persona\n";
    std::cout << "[4] Generar N personas aleatorias\n";
    std::cout << "[5] Mostrar primeros N registros\n";
    std::cout << "[0] Salir\n";
    std::cout << "--------------------------------------\n";
    std::cout << "Digite una opcion: ";
}

Persona* createPersona() {
    Persona* p = new Persona();

    std::cout << "DNI: ";
    std::cin >> p->DNI;
    std::cin.ignore();

    std::cout << "Nombres y Apellidos: ";
    std::getline(std::cin, p->nombresApellidos);

    std::cout << "Nacionalidad: ";
    std::getline(std::cin, p->nacionalidad);

    std::cout << "Lugar de nacimiento: ";
    std::getline(std::cin, p->lugarNacimiento);

    std::cout << "Direccion (Departamento, Provincia, Ciudad, Distrito, Ubicacion): ";
    std::getline(std::cin, p->direccion);

    std::cout << "Telefono de referencia: ";
    std::getline(std::cin, p->telefono);

    std::cout << "Correo electronico: ";
    std::getline(std::cin, p->correoElectronico);

    std::cout << "Estado civil: ";
    std::getline(std::cin, p->estadoCivil);

    return p;
}

void displayPersona(Persona* p) {
    std::cout << "\n----- DATOS ENCONTRADOS -----\n";
    std::cout << "DNI: " << p->DNI << "\n";
    std::cout << "Nombre completo: " << p->nombresApellidos << "\n";
    std::cout << "Nacionalidad: " << p->nacionalidad << "\n";
    std::cout << "Lugar de nacimiento: " << p->lugarNacimiento << "\n";
    std::cout << "Direccion: " << p->direccion << "\n";
    std::cout << "Telefono: " << p->telefono << "\n";
    std::cout << "Email: " << p->correoElectronico << "\n";
    std::cout << "Estado civil: " << p->estadoCivil << "\n";
    std::cout << "------------------------------\n\n";
}

int main() {

    BPlusTree tree(10);   //Grado mínimo del B+ Tree
    //Función para cargar el árbol desde un archivo binario y medir el tiempo
    {
        utils::ScopeTimer timer("Carga inicial desde personas.bin");
        loadTreeFromBin(tree, "personas.bin");
    }

    bool dataChanged = false; 

    int option = 0;

    do {
        displayMenu();
        std::cin >> option;

        switch (option) {
            case 1: {
                std::cout << "\n--- Insertar persona ---\n";
                Persona* nueva = createPersona();

                {
                    utils::ScopeTimer timer("Insertar persona");
                    tree.insert(nueva->DNI, nueva);
                }
                
                std::cout << "Persona insertada correctamente.\n";
                dataChanged = true;
                break;
            }
            case 2: {
                std::cout << "\n--- Buscar persona ---\n";
                int dni;
                std::cout << "Ingrese DNI a buscar: "; std::cin >> dni;

                Persona* encontrada = tree.search(dni);
                if (encontrada) {
                    utils::ScopeTimer timer("Encontrar persona");
                    displayPersona(encontrada);
                }
                else std::cout << "No existe persona con ese DNI.\n";

                break;
            }
            case 3: {
                std::cout << "\n--- Eliminar persona ---\n";
                int dni;
                std::cout << "Ingrese DNI a eliminar: "; std::cin >> dni;

                {
                    utils::ScopeTimer timer("Eliminar persona");
                    tree.deleteKey(dni);
                }

                std::cout << "Persona eliminada.\n";
                dataChanged = true;
                break;
            }
            case 4: {
                long long n;
                std::cout << "Cuantas personas aleatorias desea generar?: ";
                std::cin >> n;
                {
                    utils::ScopeTimer timer("Generar e insertar " + std::to_string(n) + " personas");
                    generateNPersonas(tree, n);
                }
                std::cout << "Generacion completada.\n";
                dataChanged = true;
                break;
            }
            case 5: {
                std::size_t N;
                std::cout << "Cuantos registros desea recorrer?: ";
                std::cin >> N;

                bool mostrar;
                std::cout << "Desea mostrarlos en pantalla? (1 = si, 0 = no): ";
                std::cin >> mostrar;

                if (mostrar) {
                    if (N > 250) {
                        std::cout << "Se limitaran los resultados a 250 para evitar saturar la pantalla.\n";
                        N = 250;
                    }
                    std::size_t mostrados = tree.visitFirstN(N, true);
                    std::cout << "\nSe mostraron " << mostrados << " registros.\n";
                } else {
                    utils::ScopeTimer timer("Recorrido de primeros N registros (sin imprimir)");
                    std::size_t visitados = tree.visitFirstN(N, false);
                    std::cout << "Registros recorridos: " << visitados << "\n";
                }

                break;
            }
            
            case 0:
                std::cout << "Saliendo...\n";
                break;
            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
//Si estamos en Windows, usar system("pause") y system("cls")
#ifdef _WIN32
        system("pause");
        system("cls");
//Si no, usar cin.ignore() y system("clear")
#else
        std::cout << "Presione ENTER para continuar...";
        std::cin.ignore();
        std::cin.get();
        system("clear");
#endif
    } while (option != 0);
    //Guardar el árbol al salir del programa y medir el tiempo
    if (dataChanged) {
        std::cout << "Se detectaron cambios. Guardando en archivo...\n";
        utils::ScopeTimer timer("Guardado a personas.bin");
        saveTreeToBin(tree, "personas.bin");
    }
    
    return 0;
}
