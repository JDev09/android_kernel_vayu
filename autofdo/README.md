# Guía de AutoFDO para `vayu` (Poco X3 Pro / SM8150)

El kernel ya tiene integrado `CONFIG_AUTOFDO_CLANG=y` y [`scripts/Makefile.autofdo`](../scripts/Makefile.autofdo):

- **Sin archivo de perfil**: compila normalmente en GitHub Actions sin errores ni overhead extra.
- **Con perfil en `autofdo/vayu.afdo`** (o pasando `CLANG_AUTOFDO_PROFILE=/ruta/perfil.afdo`): Clang y `ld.lld` (ThinLTO) activan automáticamente `-fprofile-sample-use` y `--lto-sample-profile` para optimizar rutas calientes, inlining y layout de bloques básicos.

---

## Paso 1: Compilar un kernel de captura (una sola vez)

Necesitas un build temporal con símbolos DWARF4 (`vmlinux`) y CoreSight ETM activados usando el fragmento incluido:

```bash
make O=out ARCH=arm64 vayu_defconfig vendor/vayu-autofdo-capture.config
make -j"$(nproc)" O=out ARCH=arm64 SUBARCH=arm64 DTC_EXT=dtc \
  CLANG_TRIPLE=aarch64-linux-gnu- \
  CROSS_COMPILE=aarch64-linux-gnu- \
  CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
  CROSS_COMPILE_COMPAT=arm-linux-gnueabi- \
  LD=ld.lld AR=llvm-ar NM=llvm-nm STRIP=llvm-strip \
  OBJCOPY=llvm-objcopy OBJDUMP=llvm-objdump READELF=llvm-readelf \
  HOSTCC=clang HOSTCXX=clang++ HOSTAR=llvm-ar HOSTLD=ld.lld \
  LLVM=1 LLVM_IAS=1 CC=clang
```

Guarda `out/vmlinux` (necesario en el Paso 3) y flashea `out/arch/arm64/boot/Image` (+ `dtb.img`/`dtbo.img`) en tu Poco X3 Pro.

---

## Paso 2: Comprobar CoreSight ETM y capturar `perf.data` en tu `vayu`

Con root (KowSU) y `adb shell`:

```bash
# 1. Verificar si CoreSight ETM está expuesto en tu unidad (sin bloqueo de TrustZone/EL3)
adb shell su -c "ls -la /sys/bus/coresight/devices/ && simpleperf list | grep -i cs-etm"
```

### Opción A — CoreSight ETM (ideal, máxima precisión de ramas)
Si `cs-etm` aparece disponible:

```bash
# Grabar 3 minutos de uso real (abrir apps, scroll, cámara, juegos, I/O)
adb shell su -c "simpleperf record -e cs-etm:k --duration 180 -a -o /data/local/tmp/perf.data"
adb pull /data/local/tmp/perf.data ./perf.data
```

### Opción B — Muestreo PMU (si TrustZone bloquea CoreSight ETM)
Si `cs-etm` no devuelve datos o da error de permisos de hardware, puedes capturar muestras PMU de ciclos del kernel (menos preciso en predicción de ramas que ETM, pero compatible con cualquier unidad):

```bash
adb shell su -c "simpleperf record -e cpu-cycles:k -f 4000 --duration 180 -a -o /data/local/tmp/perf.data"
adb pull /data/local/tmp/perf.data ./perf.data
```

---

## Paso 3: Convertir `perf.data` a `autofdo/vayu.afdo`

En tu PC Linux, usando `simpleperf inject` (del Android NDK) + `create_llvm_prof` (AutoFDO) o `llvm-profgen` (incluido en Neutron Clang 24):

### Si capturaste con CoreSight ETM (`cs-etm:k`):
```bash
# 1. Convertir trazas ETM a formato de ramas AutoFDO usando el vmlinux del Paso 1
simpleperf inject -i perf.data -o branch_list.data --output branch-list --binary vmlinux --symdir out/
simpleperf inject -i branch_list.data -o perf.afdo.txt --output autofdo --binary vmlinux --symdir out/

# 2. Compilar a perfil binario LLVM extbinary
create_llvm_prof --binary=out/vmlinux --profile=perf.afdo.txt --profiler=text --format=extbinary --out=autofdo/vayu.afdo
```

### Si capturaste con PMU (`cpu-cycles:k`) o `perf record`:
```bash
create_llvm_prof --binary=out/vmlinux --profile=perf.data --profiler=perf --format=extbinary --out=autofdo/vayu.afdo
```

---

## Paso 4: Activar AutoFDO automáticamente en GitHub Actions

Copia el archivo generado en `autofdo/vayu.afdo` y haz commit/push a `4.14_KSU`:

```bash
git add autofdo/vayu.afdo
git commit -m "autofdo: add captured vayu kernel profile"
git push origin 4.14_KSU
```

A partir de ese momento, `scripts/Makefile.autofdo` detecta `autofdo/vayu.afdo` automáticamente y compila el kernel de producción (ya sin `CONFIG_DEBUG_INFO` ni `CONFIG_CORESIGHT`) usando AutoFDO + ThinLTO.
