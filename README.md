# Celda Robótica de Inspección de Calidad

Proyecto del Parcial 3 de Programación Orientada a Objetos.

## 1. Equipo

| Integrante | Matrícula | Nombre | Usuario de GitHub | Clase |
| --- | --- | --- | --- | --- |
| 1 | 25218 | Néstor Hiram López Valdovinos | nestor-lopez-07 | Bascula |
| 2 | 25160 | Brayan Alberto | brayanlopez-ux | CalibradorLaser |
| 3 | 25029 | Daniel | danielhernandez-commitsD | CamaraVision |
| 4 | 25128 | Diego | Mena18-IME | SensorTemperatura |
| 5 | 25162 | Arturo | Pendiente |Durometro |
| 6 | 25085 | Jorge | Jorge-Sadurni |ReporteTurno  |

## 2. Cómo compilar y ejecutar

Desde la raíz del repositorio:

```powershell
g++ -Wall -Wextra -std=c++17 -Iinclude src/*.cpp -o celda.exe
.\celda.exe
```

Los dos experimentos se compilan y ejecutan por separado:

```powershell
g++ -Wall -Wextra -std=c++17 experimentos/memoria.cpp -o memoria.exe
.\memoria.exe

g++ -Wall -Wextra -std=c++17 experimentos/destructores.cpp -o destructores.exe
.\destructores.exe
```

## 3. Contrato de `Dispositivo` y `Calibrable`

**¿Qué errores dio el compilador al compilar el repositorio base y qué significaba cada uno?**

- `class Dispositivo` no tenía el miembro `descripcion`: `iniciarTurno()` llama a `d->descripcion()` y ese método no existía.
- `class Calibrable` no tenía el miembro `calibrar`: `iniciarTurno()` llama a `c->calibrar()` y ese método no existía.
- El tipo fuente no era polimórfico: `dynamic_cast<Calibrable*>(d)` exige que `Dispositivo` tenga al menos un método virtual.
- Las clases `CeldaInspeccion.h` y `ReporteTurno` estaban incompletas, pero la celda las utiliza.

**¿Qué métodos agregaron a Dispositivo? ¿Cuáles son virtuales puros, cuáles son const y por qué el destructor es virtual?**

- `inspeccionar(const Pieza&) const`: es virtual puro y `const`. Un dispositivo no modifica la pieza ni su propio estado al medir. Recibe `const&` para no copiar.
- `descripcion() const`: es virtual puro y `const`, ya que solo consulta información.
- Al tener métodos virtuales puros, la clase `Dispositivo` es abstracta y no se puede crear un objeto genérico.
- El destructor es virtual para que `delete` mediante un `Dispositivo*` llame al destructor de la clase derivada. Además, hace que la clase sea polimórfica y permite usar `dynamic_cast`.

**¿Qué agregaron a Calibrable y por qué no tiene atributos?**

- Agregamos `virtual bool calibrar() = 0` y un destructor virtual.
- Es una capacidad (interfaz), no un objeto con estado. El desfase pertenece a cada dispositivo concreto, así que cada uno lo guarda y lo corrige a su manera.

## 4. Cálculo a mano del reporte

Turno de 12 piezas, con los desfases ya corregidos por la calibración. `Bascula` mide `peso + desfase`, `CalibradorLaser` mide `largo + desfase` y `perfilometro` mide el perfil corregido; sus desfases quedan en `0.0`.

| Pieza | B-01 | L-01 | V-01 | T-01 | D-01 | Perfilómetro P-01 | Resultado |
| --- | --- | --- | --- | --- | --- | --- | --- |
| P-01 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTADA |
| P-02 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTADA |
| P-03 | RECHAZA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | RECHAZADA |
| P-04 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | RECHAZA | RECHAZADA |
| P-05 | ACEPTA | RECHAZA | ACEPTA | ACEPTA | ACEPTA | RECHAZA | RECHAZADA |
| P-06 | ACEPTA | ACEPTA | RECHAZA | ACEPTA | ACEPTA | ACEPTA | RECHAZADA |
| P-07 | ACEPTA | ACEPTA | ACEPTA | RECHAZA | ACEPTA | ACEPTA | RECHAZADA |
| P-08 | RECHAZA | RECHAZA | RECHAZA | ACEPTA | ACEPTA | RECHAZA | RECHAZADA |
| P-09 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | RECHAZA | ACEPTA | RECHAZADA |
| P-10 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | RECHAZA | RECHAZA | RECHAZADA |
| P-11 | ACEPTA | ACEPTA | ACEPTA | RECHAZA | ACEPTA | ACEPTA | RECHAZADA |
| P-12 | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTA | ACEPTADA |

**Reporte esperado del equipo de 6:**

| Concepto | Cantidad |
| --- | ---: |
| Inspeccionadas | 12 |
| Aceptadas | 3 |
| Rechazadas | 9 |
| Rechazos B-01 | 2 |
| Rechazos D-01 | 2 |
| Rechazos L-01 | 2 |
| Rechazos P-01 (perfilómetro) | 4 |
| Rechazos T-01 | 2 |
| Rechazos V-01 | 2 |

P-01, P-02 y P-12 son aceptadas; las otras nueve piezas tienen al menos un rechazo. El perfilómetro rechaza P-04, P-05, P-08 y P-10.

**Contraste con el programa:**

La ejecución produjo 12 piezas inspeccionadas, 3 aceptadas y 9 rechazadas. Hubo 2 rechazos por cada dispositivo, excepto el perfilómetro, que registró 4. El programa terminó con `Reporte correcto`.

## 5. Diagrama de clases

El diagrama completo debe guardarse en la raíz como `diseno_solucion.png`. Debe incluir `Dispositivo` como clase abstracta, `Calibrable` como interfaz, herencia múltiple en `Bascula` y `CalibradorLaser`, composición entre `CeldaInspeccion` y `ReporteTurno`, agregación hacia `Dispositivo`, dependencia hacia `Pieza`, virtuales puros, destructor virtual, `override` y `SensorTemperatura` como `final`.

![Diagrama de clases](diseño_solucion.png)

## 6. Documentación individual

| Integrante | Documentación de su clase | Rama del reto opcional |
| --- | --- | --- |
| Néstor Hiram López Valdovinos | `docs/25218/Bascula.md` | No |
| Brayan Alberto | `docs/25160/CalibradorLaser.md` | No |
| Daniel | `docs/25029/CamaraVision.md` | No |
| Diego | `docs/<matrícula>/SensorTemperatura.md` | No |
| Arturo | `docs/<matrícula>/ReporteTurno.md` | No |
| Jorge | `docs/<matrícula>/Durometro.md` | No |

Los resultados de los experimentos deben estar documentados en [docs/experimentos.md](docs/experimentos.md).

## 7. Prueba de extensibilidad

La prueba consistirá en crear una clase nueva que herede de `Dispositivo`, implementar `inspeccionar()` y `descripcion()`, crearla en `main` y agregarla con `celda.agregarDispositivo()`. No debe ser necesario modificar `CeldaInspeccion` ni `procesar()`: la celda solo trabaja con el contrato `Dispositivo` y ejecuta cada método por binding dinámico.

**Resultado esperado:**

- Archivos nuevos: un encabezado `include/*.h` y una implementación `src/*.cpp`.
- Archivo modificado: `main.cpp`, únicamente para crear y agregar el dispositivo.
- `CeldaInspeccion`: no debe modificarse.
- El reporte esperado puede cambiar durante la prueba, pero debe restaurarse antes de la entrega.

## 8. Reflexión del equipo

**¿Qué aprendimos en este proyecto?**

polimorfismo con métodos virtuales puros; herencia múltiple con dynamic_cast como cross-cast; por qué el destructor debe ser virtual; qué es el object slicing; diferencia entre composición y agregación.

**¿Qué cambiaríamos de nuestro proceso de trabajo como equipo?**

definir el contrato de Dispositivo y Calibrable el primer día, antes de repartir clases, y hacer commits más pequeños y frecuentes con git pull antes de empezar.

## 9. Semestral: prototipos y delegación

**Prototipos registrados en el catálogo:** `bascula`, `laser`, `camara`, `sensor`, `durometro` y `perfilometro` (la máquina de nuestra prueba de extensibilidad). La celda se arma con clones (`catalogo.crear(clave, nuevoId)`) y es dueña de ellos (`unique_ptr`).

**Responsabilidad delegada:** la decisión de aceptación. Cada dispositivo mide un valor y se lo pasa a un objeto `Criterio` (`CriterioRango`, `CriterioMaximo`), que responde si se acepta. El criterio se puede cambiar en ejecución con `cambiarCriterio(...)`, y cada clon tiene su propia copia (copia profunda).

**Compilar y ejecutar:**
```powershell
g++ -Wall -Wextra -std=c++17 -Iinclude src/*.cpp -o celda.exe
.\celda.exe
```

**Pruebas del semestral:**
```powershell
$sources = Get-ChildItem src\*.cpp | Where-Object { $_.Name -ne 'main.cpp' } | ForEach-Object { $_.FullName }
g++ -Wall -Wextra -std=c++17 -Iinclude pruebas\pruebas_semestral.cpp $sources -o pruebas.exe
if ($LASTEXITCODE -eq 0) { .\pruebas.exe }
```

Decisiones de diseño: [docs/docs/DECISION_SEMESTRAL.md/Decisiones.md](docs/docs/DECISION_SEMESTRAL.md/Decisiones.md). Fragmento del diagrama: [diseno_prototipo.png](docs/docs/DECISION_SEMESTRAL.md/diseno_prototipo.png).