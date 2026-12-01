{
  outputs = { nixpkgs, flake-utils, ...}:
  flake-utils.lib.eachDefaultSystem(system:
  let
    pkgs = import nixpkgs { inherit system; };

    aoc26 = pkgs.stdenv.mkDerivation {
      pname = "aoc26";
      version = "0.1";

      src = ./.;

      nativeBuildInputs = with pkgs; [
        cmake
        ninja
      ];
    };
  in {
    packages = {
      default = aoc26;
      inherit aoc26;
    };

    devShells.default = pkgs.mkShell {
      inputsFrom = [ aoc26 ];
    };
  });
}

