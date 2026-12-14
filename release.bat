gonmakev2 --gmakefile release.gmake --dir ./ --buildcommandecho --thread 8 --diff --outpath gonbrainfuck.exe --threadm
if not errorlevel 1 (
  call runonly.bat
) else (
  echo Error!
)