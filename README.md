# l4-task1 – Heartbeat LED (Zephyr)

## Nota sobre devicetree / alias

La consigna indica crear un alias `app-led` apuntando a `led0`.

En esta implementación:
- Se utiliza `app.overlay` para definir `app-led`
- El alias `app-led` apunta al nodo LED de la placa (LD2)

En la placa NUCLEO-F401RE:
- `led0` ya está definido en el DTS como alias de `green_led_2`
- Por lo tanto, `app-led` referencia indirectamente ese LED

No se hardcodean pines en el código C, cumpliendo con buenas prácticas de Zephyr.