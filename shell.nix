{
  pkgs ? import <nixpkgs> { },
}:
pkgs.mkShell {
  # nativeBuildInputs is usually what you want -- tools you need to run
  nativeBuildInputs = with pkgs.buildPackages; [
    cmake
    gnumake
    gcc
    gtest
	valgrind
	gf
    (pkgs.python3.withPackages (
      python-pkgs: with python-pkgs; [
        z3-solver
        matplotlib
        psutil
        matplotlib
        scipy
      ]
    ))
  ];
}
