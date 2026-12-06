# Decisiones de diseño: semestral

## Diagrama de clases: prototipos y delegación

Este fragmento muestra el catálogo de prototipos, los dispositivos calibrables y la delegación de criterios de aceptación:

![Diagrama de clases de prototipos y delegación](./diseno_prototipo.png)

### Fuente Mermaid editable

```mermaid
classDiagram
    class CatalogoPrototipos {
        -prototipos_ : map~string, unique_ptr~Dispositivo~~
        +registrar(clave, prototipo) bool
        +crear(clave, nuevoId) unique_ptr~Dispositivo~
    }
    class Dispositivo {
        <<abstract>>
        -id_ : string
        -criterio_ : unique_ptr~Criterio~
        #Dispositivo(otro : const Dispositivo&)
        +inspeccionar(pieza) bool*
        +clonar(nuevoId) unique_ptr~Dispositivo~*
        +cambiarCriterio(nuevo) bool
    }
    class Calibrable {
        <<interface>>
        +calibrar() bool*
    }
    class Bascula {
        -desfase_ : double
        +clonar(nuevoId) unique_ptr~Dispositivo~
    }
    class perfilometro {
        -desfase_ : double
        +clonar(nuevoId) unique_ptr~Dispositivo~
    }
    class Criterio {
        <<interface>>
        +acepta(valor) bool*
        +clonar() unique_ptr~Criterio~*
    }
    class CriterioRango
    class CriterioMaximo
    CatalogoPrototipos *-- Dispositivo : posee prototipos
    Dispositivo <|-- Bascula
    Dispositivo <|-- perfilometro
    Calibrable <|.. Bascula
    Calibrable <|.. perfilometro
    Dispositivo *-- Criterio : delega
    Criterio <|.. CriterioRango
    Criterio <|.. CriterioMaximo
```

## Prototipos

**¿Por qué no se puede copiar un dispositivo con el constructor de copia a través de un `Dispositivo*`?**
Porque el constructor de copia que se ejecuta depende del tipo estático del puntero (`Dispositivo`), no del objeto real. Se copiaría solo la parte base y se perdería el resto (object slicing, como en nuestro experimento 1 y en el ejemplo 06). Además `Dispositivo` es abstracta y no se puede instanciar.

**¿Qué regresa `clonar()` y quién es el dueño?**
Regresa `std::unique_ptr<Dispositivo>`. Quien llama es el dueño de la copia y esta se libera sola al destruirse el `unique_ptr`, sin `delete` manual. Elegimos `unique_ptr` sobre puntero crudo para que cada clon tenga exactamente un dueño. No usamos retorno covariante porque no funciona con `unique_ptr` (nota del ejemplo 09); todas las derivadas regresan `unique_ptr<Dispositivo>`.

**¿Mismo id o id nuevo?**
Id nuevo: `clonar(const std::string& nuevoId)`. El reporte guarda los rechazos en un `map<string,int>` indexado por id, y `main` compara contra un reporte esperado con ids como `B-01` o `P-01`. Si dos dispositivos de la celda tuvieran el mismo id, sus rechazos se sumarían en una sola entrada y no se distinguiría cuál rechazó. Por eso el que arma la celda decide el id de cada clon.

**Si se clona una báscula (o un perfilómetro) ya calibrada, ¿el clon sale calibrado?**
Sí, porque el constructor de copia copia el `desfase_`. Es el comportamiento correcto de una copia fiel. En nuestro flujo los prototipos nunca se calibran (la celda calibra sus clones en `iniciarTurno()`), así que todo clon nuevo sale con el desfase de fábrica.

**Herencia múltiple: ¿dónde se declara `clonar()`?**
Solo en `Dispositivo`, regresando `unique_ptr<Dispositivo>`. La celda y el catálogo trabajan con `Dispositivo*`, y `Bascula`, `CalibradorLaser` y `perfilometro` siguen siendo `Calibrable` (el clon es un objeto completo del mismo tipo, por lo que el `dynamic_cast<Calibrable*>` sigue funcionando). `Calibrable` es una capacidad y no necesita saber clonar; por eso no cambió.

**¿Quién es dueño de los prototipos y qué pasa si la clave no existe?**
El catálogo (`map<string, unique_ptr<Dispositivo>>`). Si la clave no existe, `crear()` regresa `nullptr` y `agregarDispositivo(nullptr)` lo ignora, así el programa no se rompe. `registrar()` rechaza prototipos nulos y claves repetidas.

**¿Quién es dueño de los clones y cuánto viven?**
Cambiamos la decisión del tercer parcial: la celda deja de usar dispositivos ajenos (agregación) y pasa a ser **dueña** de ellos (composición, `vector<unique_ptr<Dispositivo>>`). El clon vive lo mismo que la celda que lo usa. Así evitamos punteros colgantes: ya no hay un `unique_ptr` temporal cuyo `.get()` quede guardado.

## Delegación

**¿Qué cambia y qué se repite entre dispositivos?**
Se repite el esquema "medir un valor y decidir si se acepta". Cambia qué se mide (peso, largo, temperatura, defectos, dureza) y la regla (rangos distintos). La decisión es la parte que delegamos.

**¿Qué responsabilidad se delega y a quién?**
La decisión de aceptación se delega a un objeto `Criterio` (`CriterioRango`, `CriterioMaximo`). El dispositivo mide (por ejemplo, la báscula suma su desfase) y le pregunta al criterio `acepta(valor)`.

**¿Se puede cambiar el colaborador en ejecución?**
Sí: `cambiarCriterio(unique_ptr<Criterio>)`. Un criterio nulo se rechaza (regresa `false`) y se conserva el anterior, así el dispositivo nunca queda sin criterio. El constructor también rechaza uno nulo con una excepción.

**¿Se puede cambiar el colaborador en ejecución?**
Sí: `cambiarCriterio(unique_ptr<Criterio>)`. Un criterio nulo se rechaza (regresa `false`) y se conserva el anterior, así el dispositivo nunca queda sin criterio. El constructor también rechaza uno nulo con una excepción.

**Al clonar, ¿el clon comparte al colaborador o tiene su propia copia?**
Su propia copia (copia profunda): el constructor de copia protegido de `Dispositivo` hace `criterio_->clonar()`. Si se compartiera un puntero, cambiar el criterio de un clon alteraría a su prototipo y a los demás clones (problema de la copia superficial, ejemplo 10). Lo comprobamos en `pruebas/pruebas_semestral.cpp`.

**¿Y solo con herencia?**
Habría que crear una clase por cada combinación de dispositivo y regla (por ejemplo `BasculaRango10_15`, `BasculaRango10_16`, `PerfilometroRango49_7...`) y cambiar la regla en ejecución sería imposible porque el tipo se fija al crear el objeto. El número de clases crece multiplicando dispositivos por reglas.

## Ventajas y desventajas
| | Ventajas | Desventajas |
|---|---|---|
| Prototipos | Armar celdas sin conocer tipos concretos; los dispositivos ya configurados se copian | Cada clase nueva debe implementar `clonar()`; hay que cuidar la copia profunda |
| Delegación | Reglas intercambiables sin heredar; menos clases | Un objeto más por dispositivo y una llamada indirecta más |