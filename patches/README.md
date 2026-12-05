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
