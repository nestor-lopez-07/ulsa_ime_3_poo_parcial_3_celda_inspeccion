# Documentación de la clase: perfilometro

> Copia este archivo como `docs/<matrícula>/<Clase>.md` (por ejemplo, `docs/0123456/Bascula.md`) y llena tu copia. No modifiques la plantilla.

**Documentación elaborada por:** Jorge Antonio Sadurni Cerdio
**Matrícula:** 25085
**Integrante:** 6

## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**

`perfilometro` representa un perfilómetro óptico/láser de alta precisión dentro de la celda de inspección (incorporado como la máquina de la prueba de extensibilidad). De cada pieza revisa el largo (en mm), sumando su error inicial de fábrica (`desfase_`). Una vez calibrado, acepta la pieza si su largo está dentro del rango de 49.7 a 50.3 mm (ambos límites incluidos).

**¿Quién usa tu clase y para qué?**

1. **`CatalogoPrototipos`:** Guarda una instancia maestra (`"P-00"`) y fabrica clones nuevos bajo demanda mediante `clonar(nuevoId)` sin conocer su tipo concreto.
2. **`CeldaInspeccion`:** Recibe los clones (`"P-01"`) como `std::unique_ptr<Dispositivo>` (composición). Durante `iniciarTurno()`, detecta mediante `dynamic_cast<Calibrable*>` que el perfilómetro es calibrable y ejecuta `calibrar()`. Durante `procesar(pieza)`, llama polimórficamente a `inspeccionar()` y `descripcion()`.

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?**

Hereda de dos clases mediante herencia múltiple:
- **`Dispositivo`:** Porque el perfilómetro *es* un dispositivo de inspección; esto permite almacenarlo en el catálogo, clonarlo polimórficamente y evaluarlo dentro de la celda sin que esta conozca su tipo concreto.
- **`Calibrable`:** Porque *tiene* la capacidad de calibrarse para poner en cero su error de fábrica. `Calibrable` es una interfaz pura sin atributos ni conocimiento de clonación.

**Atributos propios de tu clase y para qué sirve cada uno:**

- `double desfase_` (en mm): Representa el error de fábrica del perfilómetro. Se inicializa en `+0.25` mm en el constructor y se restablece a `0.0` mm cuando se ejecuta `calibrar()`. Es `private` para que ninguna clase externa altere la medición. Los atributos `id_` y `criterio_` los hereda de `Dispositivo`.

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

- `bool inspeccionar(const Pieza& pieza) const override`: Calcula el largo medido (`pieza.largo() + desfase_`) y delega la decisión de aceptación al método protegido `evaluar(...)` de `Dispositivo`, el cual consulta `criterio_->acepta(valor)`.
- `std::string descripcion() const override`: Devuelve `"Perfilometro"`.
- `bool calibrar() override`: Implementa el contrato de `Calibrable`, poniendo `desfase_ = 0.0` y devolviendo `true`.
- `std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override`: Implementa el patrón Prototipo para duplicar el perfilómetro con un nuevo identificador.

**¿Qué métodos de tu clase son `const` y por qué?**

`inspeccionar()`, `descripcion()` y `clonar()` son `const` porque solo consultan el estado del dispositivo o generan una copia nueva sin modificar el objeto original. `calibrar()` no es `const` porque altera el valor de `desfase_`.

**Lo particular de tu clase.**

- **Calibración:** Modelé el desfase de fábrica con `desfase_ = +0.25` mm, que se suma al largo real hasta que `iniciarTurno()` ejecuta `calibrar()` vía `dynamic_cast<Calibrable*>` y lo deja en `0.0`.
- **Extensibilidad:** Para integrar esta máquina nueva al sistema no fue necesario modificar ni una línea de `CeldaInspeccion` ni de `CatalogoPrototipos`; bastó con heredar de `Dispositivo` y `Calibrable` y registrar el prototipo en `main.cpp`.

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

Compilé el proyecto completo con `g++ -Wall -Wextra -std=c++17 -Iinclude src/*.cpp -o celda` sin errores ni advertencias y comprobé los resultados contra el cálculo a mano:

- **Piezas rechazadas (`P-01: 4`):** Rechazó `P-04` (50.5 mm), `P-05` (50.7 mm), `P-08` (51.0 mm) y `P-10` (49.6 mm) por quedar fuera de `[49.7, 50.3]`. En particular, `P-04` era aceptada antes de integrar el perfilómetro, reduciendo el total de aceptadas del turno de 4 a 3 (`P-01`, `P-02`, `P-12`).
- **Prueba de límite incluido:** `P-11` (50.3 mm) fue aceptada, confirmando que el rango `[49.7, 50.3]` es cerrado.
- **Independencia clon-prototipo (`pruebas_semestral.cpp`):** Verifiqué que calibrar el clon `"P-01"` deja intacto el `desfase_` (`+0.25` mm) del prototipo maestro `"P-00"` en el catálogo.

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

- **Regla de inspección y código muerto:** Al revisar la implementación inicial detecté una instrucción `return pieza.defectos() <= 1;` escrita después de un `return` previo que nunca se ejecutaba. Se limpió la implementación para dejar clara la regla de largo `[49.7, 50.3]` mm delegada al `CriterioRango` (y documentando la variante de doble criterio si se requiere evaluar también defectos).
- **Nombre de archivo en Git:** Se mantuvo el nombre en minúsculas (`perfilometro.h` y `perfilometro.cpp`) para evitar conflictos de renombrado en sistemas de archivos insensibles a mayúsculas/minúsculas en Windows.

**Errores que encontraste y cómo los corregiste:**

- **Diferencia en el reporte esperado:** Al agregar `perfilometro` al turno, `main.cpp` mostraba `Reporte con diferencias` porque `P-04` pasó de aceptada a rechazada. Se actualizó el `ReporteTurno esperado` a 3 aceptadas e incluyendo `"P-01": 4`, obteniendo `Reporte correcto`.

## 5. Actualización Semestral: Prototipos y Delegación

**Delegación (`CriterioRango`):**

En el semestral se separó la medición física de la regla de aceptación. En el constructor de `perfilometro` se pasa `std::make_unique<CriterioRango>(49.7, 50.3)` a `Dispositivo`. Dentro de `inspeccionar()`, el perfilómetro calcula `pieza.largo() + desfase_` y delega la decisión a `evaluar(...)`. Gracias a esto, es posible modificar los límites de tolerancia del perfilómetro en tiempo de ejecución mediante `cambiarCriterio()` sin crear clases derivadas nuevas.

**Patrón Prototipo y Copia Profunda (`clonar`):**

El método `clonar(nuevoId)` invoca `std::make_unique<perfilometro>(*this)`, lo cual copia su `desfase_` y dispara el constructor de copia protegido de `Dispositivo`, realizando una **copia profunda** de su colaborador mediante `otro.criterio_->clonar()`. Finalmente asigna el nuevo identificador (`copia->asignarId(nuevoId)`) para que `ReporteTurno` contabilice sus rechazos de forma independiente bajo `"P-01"` sin afectar al prototipo `"P-00"` del catálogo.