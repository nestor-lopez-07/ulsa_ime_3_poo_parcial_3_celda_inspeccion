#include "perfilometro.h"

#include "CriterioRango.h"

namespace calidad
{

    perfilometro::perfilometro(const std::string &id)
        : Dispositivo(id, std::make_unique<CriterioRango>(49.7, 50.3)), desfase_(+0.25) {}

    bool perfilometro::inspeccionar(const Pieza &pieza) const
    {
        return evaluar(pieza.largo() + desfase_); 
    }

    std::string perfilometro::descripcion() const { return "Perfilometro"; }

    bool perfilometro::calibrar()
    {
        desfase_ = 0.0;
        return true;
    }

    std::unique_ptr<Dispositivo> perfilometro::clonar(const std::string &nuevoId) const
    {
        auto copia = std::make_unique<perfilometro>(*this);
        copia->asignarId(nuevoId);
        return copia;
    }

} // namespace calidad