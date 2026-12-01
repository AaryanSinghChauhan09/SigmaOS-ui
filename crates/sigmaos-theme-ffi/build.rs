// The library is installed as libsigmaos-theme.so.<version> (see ./stage); its soname is the ABI
// major, so apps link against libsigmaos-theme.so.0 whatever minor version is installed.
fn main() {
    println!("cargo:rustc-cdylib-link-arg=-Wl,-soname,libsigmaos-theme.so.0");
    println!("cargo:rerun-if-changed=build.rs");
}
