{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    ghc
    cabal-install
    zsh
  ];

  IN_PROJECT_NIX_SHELL = "1";

  shellHook = ''
    case $- in
      *i*) exec zsh ;;
    esac
  '';
}
