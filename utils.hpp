#pragma once
#include <chrono>
#include <string>
#include <iostream>
#include <functional>

namespace utils {

    // ----------------------------------------
    //  RAII (Resource Acquisition Is Initialization): mide el tiempo de vida del objeto
    //  Uso:
    //  {
    //      utils::ScopeTimer t("Insertar 1M personas");
    //      ... código ...
    //  } // al salir del bloque, imprime tiempo
    // ----------------------------------------

    class ScopeTimer {
    public:
        // Constructor
        explicit ScopeTimer(const std::string& name)
            : label(name), start(std::chrono::high_resolution_clock::now())
        {}

        // Destructor
        ~ScopeTimer() {        
            auto end   = std::chrono::high_resolution_clock::now();
            auto diff  = std::chrono::duration<double, std::milli>(end - start).count();
            std::cout << "[TIMER] " << label << " tardo " 
                        << diff << " ms ("
                        << diff / 1000.0 << " s || "
                        << diff / 60000.0 << " min)\n";
        }

    private:
        std::string label;
        std::chrono::high_resolution_clock::time_point start; 
    };
    
}