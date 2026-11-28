{
  description = "just manage ";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  outputs = { self, nixpkgs }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    packages.${system}.default = pkgs.stdenv.mkDerivation {
      pname = "jm";
      version = "0.1.0";
      src = self;
      nativeBuildInputs = [ pkgs.pkg-config ];
      buildInputs = [ pkgs.gtk4 pkgs.gtk4-layer-shell ];
      buildPhase = "make";
      installPhase = ''
        runHook preInstall
        install -Dm755 jm $out/bin/jm
        runHook postInstall
      '';
    };
  };
}
