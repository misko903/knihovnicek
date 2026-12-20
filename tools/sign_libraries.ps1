#requires -Version 7.4
<#
Checks and signs the list of libraries, assets/kniznice.json (docs/kniznice.md):
    pwsh tools/sign_libraries.ps1
Needs git, python (with ziglang) and minisign. minisign asks for the password of the key itself.
It commits and publishes nothing.
#>
param(
    [string]$Key = (Join-Path $HOME '.minisign\knihovnicek-ed25519.key')
)
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$root = Split-Path $PSScriptRoot
$name = 'kniznice.json'
$list = Join-Path $root "assets/$name"
function Stop-Signing([string]$why) { Write-Host "ZASTAVENÉ: $why" -ForegroundColor Red; exit 1 }

foreach ($tool in 'git', 'python', 'minisign') {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) { Stop-Signing "chýba program $tool" }
}
if (-not (Test-Path $Key)) { Stop-Signing "nenašiel som kľúč $Key" }
# git would change the line ends and the signature would no longer fit
if ([IO.File]::ReadAllBytes($list) -contains 13) { Stop-Signing "$name musí mať konce riadkov LF" }

$serial = [long](Get-Content -Raw $list | ConvertFrom-Json).serial
git -C $root fetch --quiet origin main
$published = 0
if (git -C $root ls-tree --name-only origin/main "assets/$name") {
    $published = [long](git -C $root show "origin/main:assets/$name" | Out-String | ConvertFrom-Json).serial
}
# the same number only for the same content: readers with this number would not ask for the changed list
$changed = $published -and [bool](git -C $root diff --name-only origin/main -- "assets/$name")
if ($serial -lt $published -or ($changed -and $serial -eq $published)) {
    Stop-Signing "serial je $serial, zverejnený je $published; zvýšte ho"
}

python (Join-Path $root 'tools/gen_libraries.py')
Write-Host 'Spúšťam testy…' -ForegroundColor Cyan
$log = python (Join-Path $root 'tools/hosttest.py') 2>&1 | Select-Object -Last 1
if ("$log" -notmatch ' 0 failures$') { Stop-Signing "testy neprešli: $log" }

Write-Host "`nZoznam $serial, zmeny oproti zverejnenému ($published):" -ForegroundColor Cyan
if ($published) { git -C $root --no-pager diff origin/main -- "assets/$name" }
else { Write-Host '  prvý zoznam'; Get-Content $list | Write-Host }
if ((Read-Host "`nPoznáš všetky tieto zmeny a adresy? Napíš ano") -notin 'ano', 'áno') { Stop-Signing 'nepotvrdené' }

$keys = @(Select-String '^"(RW[^"]+)",$' (Join-Path $root 'src/core/update_keys.inc') |
        ForEach-Object { $_.Matches[0].Groups[1].Value })
$comment = "$name $serial"
$new = "$list.minisig.new"
try {
    Write-Host "`nPodpisujem, minisign si vypýta heslo ku kľúču:" -ForegroundColor Cyan
    minisign -S -s $Key -t $comment -x $new -m $list
    # check it the way the reader does: one of the two keys, pre-hashed, the exact comment
    $lines = Get-Content $new
    $algorithm = [Text.Encoding]::ASCII.GetString([Convert]::FromBase64String($lines[1]), 0, 2)
    if ($algorithm -cne 'ED') { Stop-Signing 'iný formát podpisu: kľúč treba vytvoriť s voľbou -E (docs/podpisovanie.md)' }
    if ($lines[2] -cne "trusted comment: $comment") { Stop-Signing 'nesedí podpísaná poznámka' }
    $valid = $false
    foreach ($k in $keys) {
        try { minisign -V -H -q -P $k -x $new -m $list; $valid = $true; break } catch { }
    }
    if (-not $valid) { Stop-Signing 'podpis nesedí so žiadnym kľúčom v aplikácii' }
    [IO.File]::WriteAllText("$list.minisig", ($lines -join "`n") + "`n")
} finally {
    if (Test-Path $new) { Remove-Item $new }
}
Write-Host "Zoznam $serial je podpísaný. Zapíšte ho do gitu aj s podpisom a dostaňte do vetvy main." -ForegroundColor Green
