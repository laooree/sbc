{ pkgs ? import <nixpkgs> {} }:

pkgs.stdenv.mkDerivation {
    pname = "sbc";
    version = "0.1.0";

    src = ./.;

    nativeBuildInputs = [
        pkgs.clang
        pkgs.gnumake
    ];

    buildInputs = [
        pkgs.editline
    ];

    installPhase = ''
        mkdir -p $out/bin
        cp sbc $out/bin/
    '';
}
