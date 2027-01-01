{
  description = "Nix Flake for this yeah bro";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixpkgs-unstable";
  };

  outputs = {
    self,
    nixpkgs,
    ...
  }: let
    system = "x86_64-linux";
  in {
    devShells."${system}".default = let
      pkgs = import nixpkgs {inherit system;};
    in
      pkgs.mkShell {
        packages = with pkgs; [
          git
          bear
        ];

        nativeBuildInputs = [
          pkgs.gcc
          pkgs.gnumake
          pkgs.pkg-config
        ];
      };
  };
}
