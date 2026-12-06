#include <iostream>
#include <memory>

#include "Bascula.h"
#include "CalibradorLaser.h"
#include "CamaraVision.h"
#include "CatalogoPrototipos.h"
#include "CeldaInspeccion.h"
#include "DatosTurno.h"
#include "Durometro.h"
#include "ReporteTurno.h"
#include "SensorTemperatura.h"
#include "perfilometro.h"

int main() {
   
    calidad::CatalogoPrototipos catal
    ogo;
    catalogo.registrar("bascula", std::make_unique<calidad::Bascula>("B-00"));
    catalogo.registrar("laser", std::make_unique<calidad::CalibradorLaser>("L-00"));
    catalogo.registrar("camara", std::make_unique<calidad::CamaraVision>("V-00"));
    catalogo.registrar("sensor", std::make_unique<calidad::SensorTemperatura>("T-00"));
    catalogo.registrar("durometro", std::make_unique<calidad::Durometro>("D-00"));
    catalogo.registrar("perfilometro", std::make_unique<calidad::perfilometro>("P-00"));

    
    calidad::CeldaInspeccion celda;
    celda.agregarDispositivo(catalogo.crear("bascula", "B-01"));
    celda.agregarDispositivo(catalogo.crear("laser", "L-01"));
    celda.agregarDispositivo(catalogo.crear("camara", "V-01"));
    celda.agregarDispositivo(catalogo.crear("sensor", "T-01"));
    celda.agregarDispositivo(catalogo.crear("durometro", "D-01"));
    celda.agregarDispositivo(catalogo.crear("perfilometro", "P-01"));

    celda.iniciarTurno();

    for (const calidad::Pieza& pieza : calidad::piezasDelTurno()) {
        celda.procesar(pieza);
    }

    std::cout << '\n' << celda.reporte();

    calidad::ReporteTurno esperado(12, 3,
        {{"B-01", 2}, {"D-01", 2}, {"L-01", 2}, {"P-01", 4}, {"T-01", 2}, {"V-01", 2}});
    std::cout << (celda.reporte() == esperado ? "Reporte correcto"
                                              : "Reporte con diferencias") << '\n';
    return 0;
}