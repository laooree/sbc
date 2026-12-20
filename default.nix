{ pkgs ? import <nixpkgs> {} }:

let
  ghc = pkgs.haskellPackages.ghcWithPackages (p: [ p.haskeline ]);
in
pkgs.stdenv.mkDerivation {
  pname = "sbc";
  version = "0.0.1.0";

  src = pkgs.lib.cleanSource ./.;

  nativeBuildInputs = [ ghc ];

  makeFlags = [ "PREFIX=${placeholder "out"}" ];

  meta = {
    description = "Stack-based calculator";
    mainProgram = "sbc";
  };
}
