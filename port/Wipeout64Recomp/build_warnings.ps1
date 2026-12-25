# Wyciaga wszystkie ostrzezenia z logu budowy do pliku tekstowego (podsumowanie wg typu + pelna lista z kontekstem).
param([string]$Log, [string]$Out)
$l = Get-Content -LiteralPath $Log -Encoding UTF8
$blocks = New-Object System.Collections.Generic.List[string]
$kinds = @{}
$seen = @{}
for ($i = 0; $i -lt $l.Count; $i++) {
    if ($l[$i] -match 'warning:') {
        $key = $l[$i]
        if ($seen.ContainsKey($key)) { continue }   # to samo ostrzezenie z kilku jednostek kompilacji tylko raz
        $seen[$key] = 1
        $k = if ($l[$i] -match '\[(-W[^\]]+)\]') { $Matches[1] } else { '(bez kategorii)' }
        if ($kinds.ContainsKey($k)) { $kinds[$k]++ } else { $kinds[$k] = 1 }
        $b = @($l[$i])
        for ($j = 1; $j -le 2 -and ($i + $j) -lt $l.Count; $j++) { if ($l[$i + $j] -notmatch 'warning:') { $b += $l[$i + $j] } }
        $blocks.Add(($b -join "`r`n"))
    }
}
$o = @()
$o += "OSTRZEZENIA Z BUDOWY ($(Get-Date -Format 'yyyy-MM-dd HH:mm'))"
$o += "Unikalnych ostrzezen: $($blocks.Count)   (wszystkich linii 'warning:' w logu: $(($l | Select-String 'warning:').Count))"
$o += ''
$o += 'PODSUMOWANIE WG KATEGORII:'
foreach ($e in ($kinds.GetEnumerator() | Sort-Object Value -Descending)) { $o += ('  {0,5}  {1}' -f $e.Value, $e.Key) }
$o += ''
$o += '==================== PELNA LISTA ===================='
foreach ($b in $blocks) { $o += $b; $o += '' }
$o | Set-Content -LiteralPath $Out -Encoding UTF8
Write-Host "Unikalnych ostrzezen: $($blocks.Count)"
