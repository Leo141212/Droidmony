# Samsung Exynos & Xclipse GPUs (940 / 950 / 960)

Samsung Exynos SoCs with AMD RDNA-based Xclipse GPUs expose Samsung's `sgpu` DRM kernel driver on a `/dev/dri/renderD*` node (for example `/dev/dri/renderD128` reporting `name = "amdgpu"`). Display controllers on the same SoC also appear under `/dev/dri/` (such as `exynos-drmdpu` on `renderD129`), so Droidmony explicitly queries `DRM_IOCTL_VERSION` and selects only the node whose driver name is `"amdgpu"`.

## Supported GPUs

The bundled driver is built from [`JimVulkan/radv-xclipse`](https://github.com/JimVulkan/radv-xclipse) (pinned at `v1.9.5`, Mesa 27.0.0-devel) together with `libdrm 2.4.133` and its two `sgpu` patches (`libdrm-xclipse-mmr-cache.patch` and `libdrm-xclipse-handle-table.patch`).

| GPU | SoC | Status |
|---|---|---|
| **Xclipse 940** | Exynos 2400 / 2400e (`s5e9945`) | Experimental (DRM node detection verified on-device) |
| **Xclipse 950** | Exynos 2500 | Experimental (supported by `radv-xclipse`) |
| **Xclipse 960** | Exynos 2600 | Experimental (supported by `radv-xclipse`) |
| Xclipse 920 / 530 / 540 / 550 | Exynos 2200 / 1380 / 1480 / 1580 | Also supported by `radv-xclipse`, untested |

## How it integrates

- **`drivers/xclipse.h`**: Probes `/dev/dri/renderD128`..`renderD131` with `DRM_IOCTL_VERSION` and selects the `amdgpu` render node.
- **`drivers/xclipse/xclipse.sh`**: Cross-compiles `libvulkan_radeon.so` (`build/vulkan.radv.so`) against HarmonyOS's musl sysroot with `drivers/mesa/cross.sh`, statically linking Alpine's `libstdc++` and `libsupc++` for RADV's ACO compiler. It also uses the `pthread_cancel` shim from `drivers/mali/libc.c`. Applies the same six common hunks from `drivers/mesa/mesa.patch` as the Mali build. No LLVM or host shader compilers are required. If the sysroot predates these static libraries, remove it and rerun `sh tools/sysroot.sh`.
- **`drivers/vulkan/icd.cc`**: Selects `vulkan.radv.so` when neither `/dev/kgsl-3d0` (Adreno) nor `/dev/mali0` (Mali) is present and `xc_present()` returns true.
- **`drivers/link.h`**: Recognizes `xc_open()` in `fences()` so the display composer can start. Android exposes no `sw_sync` or KCPU fence queue on Exynos, so `seq_fd()` returns `-1` (immediately signaled per the Vulkan `SYNC_FD` spec).
- **`runtime/sys.cc`**: Exposes `/dev/dri` and `/dev/dri/renderD128`..`renderD131` to HarmonyOS processes (not `card*` KMS nodes).
- **`Limits.kt`**: Accepts Exynos devices when a `/dev/dri/renderD*` node exists on Samsung SoCs (`Build.SOC_MANUFACTURER == "Samsung"`, `s5e*`, `exynos`, or `ro.hardware.vulkan == "samsung"`).

## Building the driver

```sh
sh drivers/xclipse/xclipse.sh
```

The output is written to `build/vulkan.radv.so` and packed into `/vendor/lib64/passthrough/vulkan.radv.so` by `tools/stage.sh`.
