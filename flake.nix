{
  outputs = { nixpkgs, flake-utils, ...}:
  flake-utils.lib.eachDefaultSystem(system:
  let
    pkgs = import nixpkgs { inherit system; };

    aoc26 = pkgs.stdenv.mkDerivation {
      pname = "aoc26";
      version = "0.1";

      src = ./.;

      nativeBuildInputs = with pkgs; [ cmake ninja ];
      buildInputs = with pkgs; [ abseil-cpp gtest ];
    };
  in {
    packages = {
      default = aoc26;
      inherit aoc26;
    };

    devShells.default = pkgs.mkShell {
      inputsFrom = [ aoc26 ];
      packages = with pkgs; [
        gdb
      ];

      shellHook = ''
        alias b='cmake --build --preset dev'
        alias t='b && ctest --preset dev --output-on-failure'
        alias c='cmake --preset dev'
        [ -d build/dev ] || c
      '';
    };
  });
}

