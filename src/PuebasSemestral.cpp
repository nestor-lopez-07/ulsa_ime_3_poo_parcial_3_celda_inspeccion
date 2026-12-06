
#include <iostream>
#include <memory>

#include "Bascula.h"
#include "Calibrable.h"
#include "CatalogoPrototipos.h"
#include "CeldaInspeccion.h"
#include "CriterioRango.h"
#include "DatosTurno.h"
#include "perfilometro.h"

using namespace calidad;

static int fallas = 0;
static void verifica(bool condicion, const char* nombre) {
    std::cout << (condicion ? "[OK]    " : "[FALLA] ") << nombre << '\n';
    if (!condicion) fallas++;
}

int main() {
    const Pieza p02 = piezasDelTurno()[1];   
    const Pieza p03 = piezasDelTurno()[2];   
    const Pieza p09 = piezasDelTurno()[8];   
    const Pieza p11 = piezasDelTurno()[10];  

    CatalogoPrototipos catalogo;
    catalogo.registrar("bascula", std::make_unique<Bascula>("B-00"));
    catalogo.registrar("perfilometro", std::make_unique<perfilometro>("P-00"));

    // clon calibrado 
    auto clon1 = catalogo.crear("bascula", "B-01");
    Calibrable* c = dynamic_cast<Calibrable*>(clon1.get());
    verifica(c != nullptr, "El clon sigue siendo Calibrable (cross-cast)");
    c->calibrar();
    auto clon2 = catalogo.crear("bascula", "B-02");  
    verifica(clon1->inspeccionar(p02) == true, "Bascula calibrada ACEPTA P-02 (15.0 kg)");
    verifica(clon2->inspeccionar(p02) == false, "Bascula nueva del catalogo RECHAZA P-02 (desfase +0.4)");

    // prueba de extensibilidad 
    auto pf1 = catalogo.crear("perfilometro", "P-01");
    dynamic_cast<Calibrable*>(pf1.get())->calibrar();
    auto pf2 = catalogo.crear("perfilometro", "P-02");  /
    verifica(pf1->inspeccionar(p11) == true, "Perfilometro calibrado ACEPTA P-11 (50.3 mm)");
    verifica(pf2->inspeccionar(p11) == false, "Perfilometro nuevo del catalogo RECHAZA P-11 (50.3 + 0.25)");

    // El clon recibe el id nuevo
    verifica(clon1->id() == "B-01" && clon2->id() == "B-02", "Cada clon tiene el id que se le pidio");

    // Clave inexistente
    verifica(catalogo.crear("no_existe", "Z-01") == nullptr, "Clave inexistente regresa nullptr");
    CeldaInspeccion celda;
    celda.agregarDispositivo(catalogo.crear("no_existe", "Z-01"));
    celda.iniciarTurno();
    verifica(true, "La celda ignora un clon nulo sin romperse");

    // prototipo nulo
    verifica(!catalogo.registrar("bascula", std::make_unique<Bascula>("B-99")), "No se permite clave repetida");
    verifica(!catalogo.registrar("nulo", nullptr), "No se permite prototipo nulo");

    // Cambiar el criterio en ejecucion
    auto b = catalogo.crear("bascula", "B-03");  
    verifica(b->inspeccionar(p09) == false, "Antes: P-09 (14.8 + 0.4) se rechaza con rango 10-15");
    verifica(b->cambiarCriterio(std::make_unique<CriterioRango>(10.0, 16.0)), "cambiarCriterio acepta uno valido");
    verifica(b->inspeccionar(p09) == true, "Despues: P-09 se acepta con rango 10-16");
    verifica(!b->cambiarCriterio(nullptr), "cambiarCriterio rechaza un criterio nulo");
    verifica(b->inspeccionar(p09) == true, "Tras el nulo, se conserva el criterio anterior");

    //Copia PROFUNDA del colaborador
    auto x = catalogo.crear("bascula", "B-04");
    auto y = catalogo.crear("bascula", "B-05");
    x->cambiarCriterio(std::make_unique<CriterioRango>(0.0, 100.0));
    verifica(x->inspeccionar(p03) == true, "Clon X con rango 0-100 acepta P-03 (16.2 kg)");
    verifica(y->inspeccionar(p03) == false, "Clon Y (mismo prototipo) sigue rechazando P-03");
    verifica(catalogo.crear("bascula", "B-06")->inspeccionar(p03) == false, "El prototipo no cambio");

    std::cout << (fallas == 0 ? "\nTODAS LAS PRUEBAS PASARON\n" : "\nHAY FALLAS\n");
    return fallas;
}