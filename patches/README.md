# Extra steps for LineageOS 23.2

1. Copy `local_manifest-msm8996.xml` to `.repo/local_manifests/` and `repo sync`.
2. Link the pickup files the manifest no longer creates:

       ln -s ../common/os_pickup.bp hardware/qcom-caf/msm8996/Android.bp
       ln -s ../common/os_pickup.mk hardware/qcom-caf/msm8996/Android.mk

3. `git -C build/make apply $PWD/device/motorola/ali/patches/build_make-legacy-kernel-headers.patch`
4. `git -C hardware/qcom-caf/msm8996/audio apply $PWD/device/motorola/ali/patches/qcom_audio_msm8996-thread-signature.patch`

## Installing from TWRP

The zip's update-binary needs a newer kernel than TWRP runs (3.18). Replace
`META-INF/com/google/android/update-binary` with the one from a LineageOS 22.2
zip before sideloading.

## Android 17 (lineage-24.2) extras
- The 4.9 kernel needs an aarch64 gcc prefix (A17 manifest no longer has it). Clone:
  `git clone --depth 1 -b android-12.0.0_r1 https://android.googlesource.com/platform/prebuilts/gcc/linux-x86/aarch64/aarch64-linux-android-4.9 prebuilts/gcc/linux-x86/aarch64/aarch64-linux-android-4.9`
  (BoardConfigCommon.mk sets KERNEL_CROSS_COMPILE to it).
- patches/connectivity-netbpfload-kernel-gates.patch for packages/modules/Connectivity
  (netbpfload kernel gates warn only, 5.4 netd stats programs accepted, local-net and
  loopback ringbuf consumers skipped when the 5.10-only maps are missing).
- patches/libmeminfo-gpumem-no-abort.patch for system/memory/libmeminfo (gpuMem BPF map is
  absent on 4.9; return false instead of abort() in system_server).
- patches/wifi-hal-static-chip-modes.patch for hardware/interfaces (wifi HAL keeps its static chip
  modes; the driver's dynamic matrix renamed the mode to 3 and the framework's cached chip info
  then failed configureChip after the next HAL start).
- patches/hidl-allow-displayservice.patch (system/tools/hidl) and
  patches/frameworks-displayservice-hidl.patch (frameworks/hardware/interfaces): restore
  android.frameworks.displayservice@1.0, which the camera HAL blob camera.msm8953.so needs.
- patches/qcom_power-no-displayconfig-v12.patch for vendor/qcom/opensource/power.
- The kernel (branch lineage-24.2) reports uname 5.4.302 to bpfloader/netbpfload/netd only.
