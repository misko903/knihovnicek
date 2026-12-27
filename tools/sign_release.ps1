#requires -Version 7.4
<#
Signs a draft release and publishes it (docs/podpisovanie.md):
    pwsh tools/sign_release.ps1 v0.4.0
Needs git, gh (signed in) and minisign. minisign asks for the password of the key itself.
#>
param(
    [Parameter(Mandatory)][ValidatePattern('^v\d+\.\d+(\.\d+)?$')][string]$Version,
    [string]$Key = (Join-Path $HOME '.minisign\knihovnicek-ed25519.key')
)
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$repo = 'misko903/knihovnicek'
$root = Split-Path $PSScriptRoot
function Stop-Signing([string]$why) { Write-Host "ZASTAVENÉ: $why" -ForegroundColor Red; exit 1 }

# People see all the files of a release; this tells them which one is for them. It goes before the part GitHub generates.
function Add-InstallNote([string]$notes) {
    $note = 'Na inštaláciu stiahnite len `knihovnicek-pocketbook.zip`, ostatné súbory používa aplikácia sama.'
    if ($notes.Contains($note)) { return $notes }
    $generated = [regex]::Match($notes, "(?m)^(## What's Changed|\*\*Full Changelog\*\*)")
    $at = $generated.Success ? $generated.Index : $notes.Length
    return ($notes.Substring(0, $at).TrimEnd() + "`n`n$note`n`n" + $notes.Substring($at)).Trim() + "`n"
}

foreach ($tool in 'git', 'gh', 'minisign') {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) { Stop-Signing "chýba program $tool" }
}
if (-not (Test-Path $Key)) { Stop-Signing "nenašiel som kľúč $Key" }

$release = gh release view $Version -R $repo --json isDraft,assets | ConvertFrom-Json
if (-not $release.isDraft) { Stop-Signing "$Version už je zverejnená" }

# what is being signed: the commits since the last published version
git -C $root fetch --quiet --tags origin
$commit = git -C $root rev-parse "$Version^{commit}"
$previous = gh release view -R $repo --json tagName --jq .tagName
Write-Host "`nVerzia $Version, commit $commit`nZmeny od ${previous}:" -ForegroundColor Cyan
git -C $root --no-pager log --format='  %h %an  %s' "$previous..$commit"
git -C $root --no-pager diff --stat $previous $commit
# the keys come from the version being signed: the next update will be checked with them
$keys = @(git -C $root show "${commit}:src/core/update_keys.inc" | Select-String '^"(RW[^"]+)",$' |
        ForEach-Object { $_.Matches[0].Groups[1].Value })
if ($keys.Count -ne 2) { Stop-Signing 'vo verzii nie sú dva verejné kľúče' }
Write-Host "`nVerejné kľúče v tejto verzii:"; $keys | ForEach-Object { Write-Host "  $_" }
if ((Read-Host "`nPoznáš všetky tieto zmeny aj oba kľúče? Napíš ano") -notin 'ano', 'áno') { Stop-Signing 'nepotvrdené' }

$dir = Join-Path ([IO.Path]::GetTempPath()) "knihovnicek-$([guid]::NewGuid().ToString('N'))"
New-Item -ItemType Directory $dir | Out-Null
try {
    # the zip for every reader; the programs alone only while release.yml still adds them for versions up to 0.8.2
    $programs = 'knihovnicek', 'knihovnicek-rk3566'  # for Allwinner and for RK3566
    $files = @('knihovnicek-pocketbook.zip') + @($programs | ForEach-Object { "$_.bin" } | Where-Object { $_ -in $release.assets.name })
    foreach ($f in $files) { gh release download $Version -R $repo -p $f -D $dir }

    # both programs in the zip are this version, and the ones outside it are the same
    Expand-Archive (Join-Path $dir 'knihovnicek-pocketbook.zip') (Join-Path $dir 'zip')
    foreach ($p in $programs) {
        $inZip = Join-Path $dir "zip/applications/knihovnicek/$p"
        if (-not (Test-Path $inZip)) { Stop-Signing "v zipe chýba program $p" }
        $text = [Text.Encoding]::Latin1.GetString([IO.File]::ReadAllBytes($inZip))
        if (-not $text.Contains("$Version`0")) { Stop-Signing "v programe $p nie je verzia $Version" }
        if ("$p.bin" -in $files -and (Get-FileHash (Join-Path $dir "$p.bin")).Hash -ne (Get-FileHash $inZip).Hash) {
            Stop-Signing "program v zipe je iný ako $p.bin"
        }
    }

    foreach ($f in $files) {
        $path = Join-Path $dir $f
        Write-Host "`nPodpisujem $f, minisign si vypýta heslo ku kľúču:" -ForegroundColor Cyan
        minisign -S -s $Key -t "$f $Version" -x "$path.minisig" -m $path
        # check it the way the reader does: one of the two keys, pre-hashed, the exact comment
        $lines = Get-Content "$path.minisig"
        $algorithm = [Text.Encoding]::ASCII.GetString([Convert]::FromBase64String($lines[1]), 0, 2)
        if ($algorithm -cne 'ED') { Stop-Signing 'iný formát podpisu: kľúč treba vytvoriť s voľbou -E (docs/podpisovanie.md)' }
        if ($lines[2] -cne "trusted comment: $f $Version") { Stop-Signing 'nesedí podpísaná poznámka' }
        $valid = $false
        foreach ($k in $keys) {
            try { minisign -V -H -q -P $k -x "$path.minisig" -m $path; $valid = $true; break } catch { }
        }
        if (-not $valid) { Stop-Signing 'podpis nesedí so žiadnym kľúčom v aplikácii' }
    }
    gh release upload $Version -R $repo @($files | ForEach-Object { Join-Path $dir "$_.minisig" }) --clobber
    if ((Read-Host "`nPodpisy sú nahraté. Zverejniť $Version pre všetkých? Napíš ano") -notin 'ano', 'áno') {
        Write-Host 'Nezverejnené, ostáva ako koncept.'; exit 0
    }
    $encoding = [Console]::OutputEncoding
    try {
        [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)  # else the accents from gh would be spoilt
        $notes = (gh release view $Version -R $repo --json body | ConvertFrom-Json).body
    } finally { [Console]::OutputEncoding = $encoding }
    $notesFile = Join-Path $dir 'notes.md'
    [IO.File]::WriteAllText($notesFile, (Add-InstallNote $notes))
    gh release edit $Version -R $repo --draft=false --latest --notes-file $notesFile
    Write-Host "Verzia $Version je zverejnená." -ForegroundColor Green
} finally {
    Remove-Item -Recurse -Force $dir
}
