******************************************
* How to build the libcxlmi_mrvl library *
******************************************
1. Clone the libcxlmi repository at https://github.com/computexpresslink/libcxlmi
2. Apply the libcxlmi_mrvl.patch file to the cloned libcxlmi repository:
    `git apply libcxlmi_mrvl.patch`
3. Copy the libcxlmi_port/mrvl directory inside the patched libcxlmi repository:
    `cp -r <path_to>/libcxlmi_port/mrvl <path_to>/libcxlmi/mrvl
    NOTE: Do not create a symbolic link, as this will break the build.
4. Enter the libcxlmi repository and set the build up:
    `meson setup build -Dvendor=mrvl`
    This will create a `build/` subdirectory inside `libcxlmi`.
5. Enter the `build/` directory and compile the code:
    `meson compile`
    This will create the libcxlmi and libcxlmi_mrvl libraries.