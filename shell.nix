{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
    name = "sbc-dev-shell";

    nativeBuildInputs = [
        pkgs.clang
        pkgs.gnumake
        pkgs.pkg-config
    ];

    buildInputs = [
        pkgs.editline
    ];

    shellHook = ''
        echo "sbc dev shell ready — clang $(clang --version | head -n1)"
        zsh
    '';
}
