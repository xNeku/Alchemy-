#include <iostream>
#include <memory>
#include <string>

int main() {
    // Demostración de Smart Pointers (lo que Larian quiere ver)
    auto welcome = std::make_unique<std::string>(">>> Calcinación iniciada: Entorno C++20 configurado correctamente.");
    
    std::cout << *welcome << std::endl;
    std::cout << "Alquimista, el proyecto está listo en tu Mac." << std::endl;
    
    return 0;
}
