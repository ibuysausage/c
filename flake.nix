{
  description = "A Nix-flake-based Node.js development environment";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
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
          pkgs.automake
          pkgs.autoconf
          pkgs.pkg-config
        ];

        shellHook = ''
          bear -- make
        '';
      };
  };
}
