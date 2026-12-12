gonmakev2 --gmakefile gmakefile.gmake --dir ./ --buildcommandecho --thread 4 --diff --outpath program.exe --threadm
if not errorlevel 1 (
  call runonly.bat
) else (
  echo Error!
)