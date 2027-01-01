# Nightfall terminal: welcome panel, prompt and colors. Rewritten by Nightfall when it starts; put your own extras in $PROFILE.
$global:NF = @{ E = [char]27; First = $true; LastId = -1 }
# Colors use the terminal's own palette, so they follow whatever theme you pick in Nightfall Settings.
$NF.Pal = @{ f38ba8 = 31; a6e3a1 = 32; f9e2af = 33; '89b4fa' = 34; cba6f7 = 35; '89dceb' = 36; '74c7ec' = 36; '94e2d5' = 96; f5c2e7 = 95; b4befe = 94; fab387 = 33; '6c7086' = 90; '585b70' = 90; cdd6f4 = 39 }
$NF.Set = @{}
try { foreach ($l in [IO.File]::ReadAllLines((Join-Path $env:LOCALAPPDATA 'Nightfall\nightfall.ini'), [Text.Encoding]::Unicode)) { if ($l -match '^\[(.+)\]') { $sec = $Matches[1] } elseif ($sec -eq 'terminal' -and $l -match '^(\w+)=(.*)$') { $NF.Set[$Matches[1]] = $Matches[2] } } } catch { }
function global:NFc([string]$hex, [string]$text, [switch]$b) { "$($NF.E)[$(if ($b) { '1;' })$($NF.Pal[$hex])m$text$($NF.E)[0m" }
function global:NFon($k) { $NF.Set[$k] -ne '0' }
function global:Show-Nightfall {
  $moon = '     _.._     ', '   .'' .-''`    ', '  /  /        ', '  |  |        ', '  \  ''.___.;  ', '   ''._  _.''   '
  $fade = 'f5c2e7', 'cba6f7', 'cba6f7', 'b4befe', '89b4fa', '74c7ec'
  $cv = 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
  $build = [int](Get-ItemProperty $cv -ErrorAction SilentlyContinue).CurrentBuild
  $os = "Windows $(if ($build -ge 22000) { 11 } else { 10 })  build $build"
  $cpu = "$((Get-ItemProperty 'HKLM:\HARDWARE\DESCRIPTION\System\CentralProcessor\0' -ErrorAction SilentlyContinue).ProcessorNameString)" -replace '\((R|TM)\)|CPU|\d+-Core Processor|@.*|\d+th Gen', '' -replace '\s+', ' '
  $gpu = 0..3 | ForEach-Object { (Get-ItemProperty ('HKLM:\SYSTEM\CurrentControlSet\Control\Class\{4d36e968-e325-11ce-bfc1-08002be10318}\{0:d4}' -replace '\{0:d4\}', $_.ToString('d4')) -ErrorAction SilentlyContinue).DriverDesc } | Where-Object { $_ -and $_ -notmatch 'Basic|Remote|Virtual' } | Sort-Object { $_ -notmatch 'NVIDIA|Radeon' } | Select-Object -First 1
  $up = [TimeSpan]::FromSeconds([Diagnostics.Stopwatch]::GetTimestamp() / [Diagnostics.Stopwatch]::Frequency)
  $upText = if ($up.Days) { "$($up.Days)d $($up.Hours)h" } else { "$($up.Hours)h $($up.Minutes)m" }
  $bar = { param($f) $n = [Math]::Max(0, [Math]::Min(10, [int][Math]::Round($f * 10))); (NFc $(if ($f -gt .9) { 'f38ba8' } elseif ($f -gt .75) { 'f9e2af' } else { 'a6e3a1' }) ([string][char]0x2501 * $n)) + (NFc '585b70' ([string][char]0x2501 * (10 - $n))) }
  $size = { param($b) if ($b -ge 1TB) { '{0:n1} TB' -f ($b / 1TB) } elseif ($b -ge 100GB) { '{0:n0} GB' -f ($b / 1GB) } else { '{0:n1} GB' -f ($b / 1GB) } }
  $rows = New-Object Collections.ArrayList
  [void]$rows.Add((NFc 'cba6f7' $env:USERNAME -b) + (NFc '6c7086' ' on ') + (NFc '89b4fa' $env:COMPUTERNAME -b) + (NFc '6c7086' "   up $upText"))
  if (NFon 'show_system') { [void]$rows.Add((NFc '89dceb' ([string][char]0xf17a)) + '  ' + (NFc 'cdd6f4' $os)) }
  if (NFon 'show_cpu') { [void]$rows.Add((NFc 'a6e3a1' ([string][char]0xf2db)) + '  ' + (NFc 'cdd6f4' $cpu.Trim())) }
  if (NFon 'show_gpu') { [void]$rows.Add((NFc 'fab387' ([string][char]0xf26c)) + '  ' + (NFc 'cdd6f4' $gpu)) }
  if (NFon 'show_ram') { try { Add-Type -AssemblyName Microsoft.VisualBasic; $ci = New-Object Microsoft.VisualBasic.Devices.ComputerInfo; $tm = $ci.TotalPhysicalMemory; $fm = $ci.AvailablePhysicalMemory; [void]$rows.Add((NFc 'f5c2e7' 'RAM') + ' ' + (& $bar (1 - $fm / $tm)) + '  ' + (NFc 'cdd6f4' "$(& $size $fm) free") + (NFc '6c7086' " of $(& $size $tm)")) } catch { } }
  # Only the drive this terminal was opened in.
  if (NFon 'show_drives') { try { $d = [IO.DriveInfo][IO.Path]::GetPathRoot((Get-Location -PSProvider FileSystem).ProviderPath); if ($d.IsReady -and $d.TotalSize) { [void]$rows.Add((NFc '89b4fa' $d.Name.Substring(0, [Math]::Min(2, $d.Name.Length))) + '  ' + (& $bar (1 - $d.AvailableFreeSpace / $d.TotalSize)) + '  ' + (NFc 'cdd6f4' "$(& $size $d.AvailableFreeSpace) free") + (NFc '6c7086' " of $(& $size $d.TotalSize)")) } } catch { } }
  Write-Host ''
  $pad = ' ' * $moon[0].Length
  for ($i = 0; $i -lt [Math]::Max(6, $rows.Count); $i++) { Write-Host ('  ' + $(if ($i -lt 6) { NFc $fade[$i] $moon[$i] } else { $pad }) + '  ' + $(if ($i -lt $rows.Count) { $rows[$i] })) }
}
function global:NFbranch {
  $d = $PWD.ProviderPath
  while ($d) {
    $g = Join-Path $d '.git'
    if (Test-Path -LiteralPath $g) {
      if (Test-Path -LiteralPath $g -PathType Leaf) { $t = (Get-Content -LiteralPath $g -TotalCount 1) -replace '^gitdir:\s*', ''; $g = if ([IO.Path]::IsPathRooted($t)) { $t } else { Join-Path $d $t } }
      $h = Get-Content -LiteralPath (Join-Path $g 'HEAD') -TotalCount 1 -ErrorAction SilentlyContinue
      if ($h -match '^ref: refs/heads/(.+)$') { return $Matches[1] }
      if ($h) { return $h.Substring(0, [Math]::Min(7, $h.Length)) }
      return $null
    }
    $d = Split-Path $d -Parent
  }
}
function global:prompt {
  $ok = $?; $code = $global:LASTEXITCODE
  if ($NF.First) {
    $NF.First = $false
    try {
      $m = Get-Module PSReadLine
      if ($m) {
        $e = $NF.E; $k = { param($h) "$e[$($NF.Pal[$h])m" }
        $c = @{ Command = & $k '89b4fa'; Parameter = & $k '94e2d5'; String = & $k 'a6e3a1'; Operator = & $k '89dceb'; Variable = & $k 'cba6f7'; Number = & $k 'fab387'; Comment = & $k '6c7086'; Keyword = & $k 'f5c2e7'; Member = & $k 'b4befe'; Type = & $k 'f9e2af'; Error = & $k 'f38ba8'; Default = & $k 'cdd6f4'; Selection = "$e[7m" }
        if ($m.Version -ge [version]'2.1') { $c.InlinePrediction = & $k '585b70' }
        Set-PSReadLineOption -Colors $c -BellStyle None -HistorySearchCursorMovesToEnd
        if ($m.Version -ge [version]'2.1') { Set-PSReadLineOption -PredictionSource History }
        Set-PSReadLineKeyHandler -Key UpArrow -Function HistorySearchBackward
        Set-PSReadLineKeyHandler -Key DownArrow -Function HistorySearchForward
        Set-PSReadLineKeyHandler -Key Tab -Function MenuComplete
      }
    } catch { }
  }
  $p = $PWD.ProviderPath; if (-not $p) { $p = "$PWD" }
  if ($HOME -and $p.StartsWith($HOME, [StringComparison]::OrdinalIgnoreCase)) { $p = '~' + $p.Substring($HOME.Length) }
  $parts = @($p -split '[\\/]' | Where-Object { $_ }); if ($parts.Count -gt 4) { $p = (@($parts[0], [string][char]0x2026) + $parts[-2..-1]) -join '\' }
  $line = '  ' + (NFc '89b4fa' "$([char]0xf07b)  $p" -b)
  $b = NFbranch; if ($b) { $line += '   ' + (NFc 'cba6f7' "$([char]0xf126) $b") }
  $h = Get-History -Count 1
  if ($h -and $h.Id -ne $NF.LastId) { $NF.LastId = $h.Id; $s = ($h.EndExecutionTime - $h.StartExecutionTime).TotalSeconds; if ($s -ge 1) { $line += '   ' + (NFc 'f9e2af' ("$([char]0xf017) " + $(if ($s -ge 60) { '{0}m {1}s' -f [int][Math]::Floor($s / 60), [int]($s % 60) } else { '{0:n1}s' -f $s }))) } }
  if ($NF.Admin) { $line += '   ' + (NFc 'f38ba8' 'admin' -b) }
  $Host.UI.RawUI.WindowTitle = if ($parts.Count) { $parts[-1] } else { $p }
  $global:LASTEXITCODE = $code
  "`n$line`n  $(NFc $(if ($ok) { 'a6e3a1' } else { 'f38ba8' }) ([string][char]0x276F) -b) "
}
# "l" lists a folder with icons and colors. "ls" and "dir" are untouched.
function global:l([string]$Path = '.') {
  $k = @{ zip = 0xf1c6; rar = 0xf1c6; '7z' = 0xf1c6; png = 0xf1c5; jpg = 0xf1c5; jpeg = 0xf1c5; webp = 0xf1c5; gif = 0xf1c5; mp4 = 0xf1c8; mkv = 0xf1c8; mov = 0xf1c8; mp3 = 0xf1c7; wav = 0xf1c7; pdf = 0xf1c1; docx = 0xf1c2; xlsx = 0xf1c3; pptx = 0xf1c4; exe = 0xf17a; msi = 0xf17a; cmd = 0xf120; bat = 0xf120; ps1 = 0xf120; sh = 0xf120 }
  $code = 'js', 'ts', 'tsx', 'jsx', 'py', 'rs', 'c', 'cpp', 'h', 'cs', 'java', 'dart', 'go', 'html', 'css', 'json', 'yaml', 'yml', 'xml', 'gd', 'php'
  Write-Host ''
  Get-ChildItem -LiteralPath $Path | Sort-Object { -not $_.PSIsContainer }, Name | ForEach-Object {
    $x = $_.Extension.TrimStart('.').ToLower()
    if ($_.PSIsContainer) { $i = 0xf07b; $c = '89b4fa'; $s = '' }
    else {
      $i = if ($k.ContainsKey($x)) { $k[$x] } elseif ($code -contains $x) { 0xf121 } else { 0xf15b }
      $c = if ($i -eq 0xf121) { 'a6e3a1' } elseif ($i -in 0xf1c5, 0xf1c7, 0xf1c8) { 'f5c2e7' } elseif ($i -eq 0xf1c6) { 'fab387' } elseif ($i -in 0xf17a, 0xf120) { '94e2d5' } else { 'cdd6f4' }
      $n = $_.Length; $s = if ($n -ge 1GB) { '{0:n1} GB' -f ($n / 1GB) } elseif ($n -ge 1MB) { '{0:n1} MB' -f ($n / 1MB) } elseif ($n -ge 1KB) { '{0:n0} KB' -f ($n / 1KB) } else { "$n B" }
    }
    Write-Host ('  ' + (NFc '6c7086' ($s.PadLeft(9))) + '  ' + (NFc '585b70' $_.LastWriteTime.ToString('dd MMM HH:mm')) + '  ' + (NFc $c "$([char]$i)  $($_.Name)"))
  }
}
# "spec" shows everything about this PC. No serial numbers or addresses, so a screenshot is safe to share.
function global:spec {
  $cim = { param($c, $ns = 'root/cimv2') try { @(Get-CimInstance -ClassName $c -Namespace $ns -OperationTimeoutSec 6 -ErrorAction Stop) } catch { @() } }
  $reg = { param($k) Get-ItemProperty $k -ErrorAction SilentlyContinue }
  $size = { param($b) if ($b -ge 1TB) { '{0:n1} TB' -f ($b / 1TB) } elseif ($b -ge 100GB) { '{0:n0} GB' -f ($b / 1GB) } else { '{0:n1} GB' -f ($b / 1GB) } }
  $tidy = { param($s) ("$s" -replace '\((R|TM|C)\)|\bCPU\b|\d+-Core Processor|@.*|\d+th Gen|Corporation|Technology Co\., Ltd\.|Co\., ?Ltd\.?|\bInc\.?', '' -replace '\s+', ' ').Trim(' ', ',') }
  $bar = { param($f) $n = [Math]::Max(0, [Math]::Min(16, [int][Math]::Round($f * 16))); (NFc $(if ($f -gt .9) { 'f38ba8' } elseif ($f -gt .75) { 'f9e2af' } else { 'a6e3a1' }) ([string][char]0x2501 * $n)) + (NFc '585b70' ([string][char]0x2501 * (16 - $n))) }
  $w = $Host.UI.RawUI.WindowSize.Width; if ($w -lt 20) { $w = 120 }
  $art = $w -ge 92; $room = [Math]::Max(20, $w - $(if ($art) { 32 } else { 2 }) - 17)
  $rows = New-Object Collections.ArrayList
  $head = { param($t) [void]$rows.Add(''); [void]$rows.Add((NFc 'cba6f7' $t -b) + ' ' + (NFc '585b70' ([string][char]0x2501 * [Math]::Max(3, [Math]::Min(58, $room + 13) - $t.Length)))) }
  # icon, color, name, main text, quiet text after it
  $row = { param($i, $c, $n, $v, $q = '') if (-not "$v") { return }; $v = "$v"; if ($v.Length -gt $room) { $v = $v.Substring(0, $room - 1) + [char]0x2026 }; if ($v.Length + $q.Length + 2 -gt $room) { $q = '' }; [void]$rows.Add((NFc $c ([string][char]$i)) + '  ' + (NFc $c $n.PadRight(10)) + ' ' + (NFc 'cdd6f4' $v) + $(if ($q) { '  ' + (NFc '6c7086' $q) })) }
  $use = { param($i, $c, $n, $used, $all) if ($all -gt 0) { [void]$rows.Add((NFc $c ([string][char]$i)) + '  ' + (NFc $c $n.PadRight(10)) + ' ' + (& $bar ($used / $all)) + '  ' + (NFc 'cdd6f4' (& $size $used)) + (NFc '6c7086' " of $(& $size $all)")) } }

  $cv = & $reg 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'; $os = @(& $cim Win32_OperatingSystem)[0]
  $up = [TimeSpan]::FromSeconds([Diagnostics.Stopwatch]::GetTimestamp() / [Diagnostics.Stopwatch]::Frequency)
  [void]$rows.Add((NFc 'cba6f7' ([Environment]::UserName) -b) + (NFc '6c7086' ' on ') + (NFc '89b4fa' ([Environment]::MachineName) -b))

  & $head 'System'
  & $row 0xf17a '89dceb' 'Windows' $(if ($os) { $os.Caption -replace 'Microsoft ', '' } else { 'Windows' }) "$($cv.DisplayVersion) build $($cv.CurrentBuild)".Trim()
  $bb = @(& $cim Win32_BaseBoard)[0]; $bios = @(& $cim Win32_BIOS)[0]
  if ($bb) { & $row 0xf085 '89dceb' 'Board' ((& $tidy $bb.Manufacturer) + ' ' + $bb.Product) $(if ($bios) { "BIOS $($bios.SMBIOSBIOSVersion)" }) }
  if ($os.InstallDate) { & $row 0xf013 '89dceb' 'Installed' $os.InstallDate.ToString('d MMMM yyyy') }
  & $row 0xf017 '89dceb' 'Running' $(if ($up.Days) { "$($up.Days) d $($up.Hours) h $($up.Minutes) min" } else { "$($up.Hours) h $($up.Minutes) min" })

  & $head 'Hardware'
  $p = @(& $cim Win32_Processor)[0]
  if ($p) { & $row 0xf2db 'a6e3a1' 'Processor' (& $tidy $p.Name) ('{0} cores, {1} threads, {2:n1} GHz' -f $p.NumberOfCores, $p.NumberOfLogicalProcessors, ($p.MaxClockSpeed / 1000)) }
  $gk = 'HKLM:\SYSTEM\CurrentControlSet\Control\Class\{4d36e968-e325-11ce-bfc1-08002be10318}\'
  $gpus = @(0..7 | ForEach-Object { & $reg ($gk + $_.ToString('d4')) } | Where-Object { $_.DriverDesc -and $_.DriverDesc -notmatch 'Basic|Remote|Virtual|Parsec|Mirage' } | Sort-Object { $_.DriverDesc -notmatch 'NVIDIA|Radeon|Arc' })
  $names = @()
  foreach ($g in $gpus) {
    if ($names -contains $g.DriverDesc) { continue }; $names += $g.DriverDesc
    $vm = $g.'HardwareInformation.qwMemorySize'; $dv = $g.DriverVersion
    if ($g.DriverDesc -match 'NVIDIA') { $x = "$dv" -replace '\.', ''; if ($x.Length -ge 5) { $x = $x.Substring($x.Length - 5); $dv = $x.Substring(0, 3) + '.' + $x.Substring(3) } }
    & $row 0xf26c 'fab387' 'Graphics' (& $tidy $g.DriverDesc) ($(if ($vm -gt 1GB) { "$([Math]::Round($vm / 1GB)) GB, " }) + "driver $dv")
  }
  $st = @(& $cim Win32_PhysicalMemory)
  if ($st.Count) {
    $kind = @{ 24 = 'DDR3'; 26 = 'DDR4'; 34 = 'DDR5'; 30 = 'LPDDR4'; 35 = 'LPDDR5' }[[int]$st[0].SMBIOSMemoryType]; $sp = $st[0].ConfiguredClockSpeed; if (-not $sp) { $sp = $st[0].Speed }
    $sum = ($st | Measure-Object Capacity -Sum).Sum; $same = @($st | Select-Object -ExpandProperty Capacity -Unique).Count -eq 1
    & $row 0xf1c0 'f5c2e7' 'Memory' ("$([Math]::Round($sum / 1GB)) GB $kind".Trim() + $(if ($sp) { " at $sp MT/s" })) $(if ($same) { "$($st.Count) x $([Math]::Round($st[0].Capacity / 1GB)) GB" } else { ($st | ForEach-Object { "$([Math]::Round($_.Capacity / 1GB))" }) -join ' + ' })
  }
  if ($os) { $t = $os.TotalVisibleMemorySize * 1KB; & $use 0xf1c0 'f5c2e7' 'In use' ($t - $os.FreePhysicalMemory * 1KB) $t }

  & $head 'Storage'
  # One line per drive letter, with the disk it lives on at the end.
  $brand = { param($m) $m = ("$m" -replace '\s+', ' ' -replace '\s\d+ ?[GT]B$', '').Trim(); switch -Regex ($m) { '^ST\d' { return 'Seagate ' + ($m -replace '-.*$', '') } '^TS\d' { return "Transcend $m" } '^CT\d' { return "Crucial $m" } '^WDC WD' { return 'WD ' + $m.Substring(4) } '^WD_BLACK' { return $m -replace '^WD_BLACK', 'WD Black' } '^TOSHIBA' { return $m -replace '^TOSHIBA', 'Toshiba' } '^SAMSUNG' { return $m -replace '^SAMSUNG', 'Samsung' } default { return $m } } }
  $disks = @{}; $on = @{}
  foreach ($d in @(& $cim MSFT_PhysicalDisk 'root/Microsoft/Windows/Storage')) { $disks["$($d.DeviceId)"] = @{ Name = (& $brand $d.FriendlyName); Size = $d.Size; Kind = $(if ($d.BusType -eq 17) { 'NVMe SSD' } elseif ($d.BusType -eq 7) { 'USB' } elseif ($d.MediaType -eq 4) { 'SSD' } elseif ($d.MediaType -eq 3) { 'hard disk' }) } }
  if (-not $disks.Count) { foreach ($d in @(& $cim Win32_DiskDrive)) { $disks["$($d.Index)"] = @{ Name = (& $brand $d.Model); Size = $d.Size; Kind = '' } } }
  foreach ($q in @(& $cim MSFT_Partition 'root/Microsoft/Windows/Storage')) { if ([int]$q.DriveLetter) { $on["$([char]$q.DriveLetter)"] = "$($q.DiskNumber)" } }
  if (-not $on.Count) { foreach ($q in @(& $cim Win32_LogicalDiskToPartition)) { if ("$($q.Antecedent.DeviceID)" -match '#(\d+)') { $on["$($q.Dependent.DeviceID)".Substring(0, 1)] = $Matches[1] } } }
  $less = { param($b) if ($b -lt 1GB) { '{0:n0} MB' -f ($b / 1MB) } else { & $size $b } }
  $first = @{}; $lines = @()
  # Every drive is asked on its own, so one that does not answer cannot hold up the rest.
  $ask = @(foreach ($d in [IO.DriveInfo]::GetDrives()) { $p = [powershell]::Create().AddScript({ param($n) $d = [IO.DriveInfo]$n; if ("$($d.DriveType)" -in 'Fixed', 'Removable' -and $d.IsReady -and $d.TotalSize) { [pscustomobject]@{ Name = $d.Name; TotalSize = $d.TotalSize; TotalFreeSpace = $d.TotalFreeSpace } } }).AddArgument($d.Name); @{ P = $p; H = $p.BeginInvoke(); N = $d.Name } })
  $sw = [Diagnostics.Stopwatch]::StartNew(); $mute = @()
  $found = @(foreach ($x in $ask) { if ($x.H.AsyncWaitHandle.WaitOne([int][Math]::Max(0, 3000 - $sw.ElapsedMilliseconds))) { $x.P.EndInvoke($x.H); $x.P.Dispose() } else { $mute += $x.N.Substring(0, 2) } })
  foreach ($d in $found) {
    try {
      $l = $d.Name.Substring(0, 1); $u = $d.TotalSize - $d.TotalFreeSpace; $a = & $less $u; $b = " of $(& $size $d.TotalSize)"; $id = $on[$l]; $q = ''
      if ($id -and $disks[$id]) { if ($first[$id]) { $q = "same disk as $($first[$id]):" } else { $q = "$($disks[$id].Name)  $($disks[$id].Kind)".Trim(); $first[$id] = $l } }
      $fill = ' ' * [Math]::Max(0, 18 - $a.Length - $b.Length)
      $lines += , @(((NFc '89b4fa' ([string][char]0xf0a0)) + '  ' + (NFc '89b4fa' "$($l):".PadRight(10)) + ' ' + (& $bar ($u / $d.TotalSize)) + '  ' + (NFc 'cdd6f4' $a) + (NFc '6c7086' $b)), $fill, $q)
    } catch { }
  }
  # The disk's name goes at the end of the line, or just below when the window is narrow.
  $wide = -not ($lines | Where-Object { 38 + $_[2].Length -gt $room })
  foreach ($x in $lines) { if ($wide -or -not $x[2]) { [void]$rows.Add($x[0] + $(if ($x[2]) { $x[1] + '  ' + (NFc 'cdd6f4' $x[2]) })) } else { [void]$rows.Add($x[0]); [void]$rows.Add((' ' * 14) + (NFc '6c7086' $x[2])) } }
  foreach ($m in $mute) { & $row 0xf0a0 'f38ba8' $m 'is not answering' }
  foreach ($id in ($disks.Keys | Sort-Object)) { if (-not $first[$id] -and $on.Count) { & $row 0xf0a0 '89b4fa' 'Disk' "$($disks[$id].Name)  $($disks[$id].Kind)" "$(& $size $disks[$id].Size), no drive letter" } }

  & $head 'Around it'
  $vc = & $cim Win32_VideoController | Where-Object { $_.CurrentHorizontalResolution }
  $mn = @(& $cim WmiMonitorID 'root/wmi' | ForEach-Object { (-join ($_.UserFriendlyName | Where-Object { $_ } | ForEach-Object { [char]$_ })).Trim() } | Where-Object { $_ })
  $i = 0; foreach ($v in $vc) { & $row 0xf108 'f9e2af' 'Screen' ("$($v.CurrentHorizontalResolution) x $($v.CurrentVerticalResolution)" + $(if ($v.CurrentRefreshRate -gt 1) { " at $($v.CurrentRefreshRate) Hz" })) $(if ($i++ -eq 0) { $mn -join ', ' }) }
  $na = & $cim Win32_NetworkAdapter | Where-Object { $_.NetConnectionStatus -eq 2 -and $_.PhysicalAdapter -and $_.Name -notmatch 'Virtual|TAP|VPN|WireGuard|Hyper-V|Bluetooth' } | Select-Object -First 2
  foreach ($n in $na) { & $row $(if ($n.Name -match 'Wi-?Fi|Wireless|802\.11') { 0xf1eb } else { 0xf0e8 }) 'f9e2af' 'Network' (& $tidy $n.Name) $(if ($n.Speed -gt 0 -and $n.Speed -lt 1e12) { if ($n.Speed -ge 1e9) { "$([Math]::Round($n.Speed / 1e9, 1)) Gbit/s" } else { "$([Math]::Round($n.Speed / 1e6)) Mbit/s" } }) }
  $bt = @(& $cim Win32_Battery)[0]; if ($bt) { & $row 0xf0e7 'f9e2af' 'Battery' "$($bt.EstimatedChargeRemaining)%" }
  [void]$rows.Add(''); [void]$rows.Add((('f38ba8', 'fab387', 'a6e3a1', '94e2d5', '89b4fa', 'cba6f7', 'f5c2e7', 'cdd6f4') | ForEach-Object { NFc $_ ([string][char]0x25CF) }) -join '  ')

  # The moon: a circle with a second circle cut out of it, two dots per letter, plus a few stars.
  $pic = @()
  if ($art) {
    $E = $NF.E; $fade = 95, 95, 35, 35, 35, 94, 94, 34, 34, 34, 36, 36, 36
    $on = { param($x, $y) (($x - 12.5) * ($x - 12.5) + ($y - 12.5) * ($y - 12.5) -le 150) -and (($x - 18.5) * ($x - 18.5) + ($y - 9) * ($y - 9) -gt 100) }
    $star = @{ '18,3' = 1; '22,6' = 1; '16,5' = 1 }
    for ($y = 0; $y -lt 13; $y++) { $l = "$E[$($fade[$y])m"; for ($x = 0; $x -lt 26; $x++) { $a = & $on $x (2 * $y); $b = & $on $x (2 * $y + 1); $l += if ($a -and $b) { [char]0x2588 } elseif ($a) { [char]0x2580 } elseif ($b) { [char]0x2584 } elseif ($star["$x,$y"]) { "$E[33m$([char]0x25CF)$E[$($fade[$y])m" } else { ' ' } }; $pic += "$l$E[0m" }
  }
  $top = [Math]::Max(0, [int][Math]::Floor(($rows.Count - $pic.Count) / 2))
  Write-Host ''
  for ($i = 0; $i -lt [Math]::Max($rows.Count, $pic.Count); $i++) { $m = $i - $top; Write-Host ($(if ($art) { '  ' + $(if ($m -ge 0 -and $m -lt $pic.Count) { $pic[$m] } else { ' ' * 26 }) + '    ' } else { '  ' }) + $(if ($i -lt $rows.Count) { $rows[$i] })); Start-Sleep -Milliseconds 12 }
}
Set-Alias specs spec -Scope Global
try { $NF.Admin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator) } catch { }
try { if ((NFon 'panel') -and $Host.UI.RawUI.WindowSize.Width -ge 60) { Show-Nightfall } } catch { }
