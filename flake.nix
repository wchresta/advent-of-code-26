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
        clang-tools
      ];

      shellHook = ''
        alias b='cmake --build --preset dev'
        alias t='b && ctest --preset dev --output-on-failure'
        alias c='cmake --preset dev'
        alias f='clang-format -i src/*.cpp src/*.h'
        r() { cmake --preset dev && ./build/dev/''${1}_main; }
        [ -d build/dev ] || cmake --present dev
      '';
    };
  });
}

