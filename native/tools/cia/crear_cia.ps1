# Crea sims2.cia a partir de la ELF del port (native/build/ASJP-3ds/ASJP.elf). El CIA sale de tu ROM: no lo compartas.
$ErrorActionPreference = "Stop"
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$tools = Join-Path $here "..\..\..\..\tools\ctr"
Set-Location $here
& "$tools\bannertool.exe" makebanner -i banner.png -a banner.wav -o banner.bnr
& "$tools\makerom.exe" -f cia -o sims2.cia -elf ..\ASJP-3ds\ASJP.elf -rsf sims2.rsf -icon icon.smdh -banner banner.bnr -target t -exefslogo
Get-Item sims2.cia | Select-Object Name, Length
