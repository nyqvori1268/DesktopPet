param(
  [Parameter(Mandatory=$true)][string]$Repository,
  [string]$GitPath = '',
  [string]$PackageDirectory = $PSScriptRoot,
  [switch]$VerifyOnly
)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$Base = 'ed3c2960f9b8a6fe5505c8f427de9193ddd702ce'
$Patch = Join-Path $PackageDirectory 'DesktopPet-1.7.4-native-animation-and-fullscreen-fix.patch'
if (-not $GitPath) {
  $Command = Get-Command git -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
  if ($Command) { $GitPath = $Command.Source }
  elseif ($env:LOCALAPPDATA) {
    $Candidate = Get-ChildItem -Path "$env:LOCALAPPDATA\GitHubDesktop\app-*\resources\app\git\cmd\git.exe" -File -ErrorAction SilentlyContinue | Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if ($Candidate) { $GitPath = $Candidate.FullName }
  }
}
if (-not $GitPath -or -not (Test-Path -LiteralPath $GitPath -PathType Leaf)) { throw 'Git not found; pass a trusted executable with -GitPath.' }
function Invoke-CheckedGit {
  $Output = & $GitPath --no-pager @args
  if ($LASTEXITCODE -ne 0) { throw "Git failed (exit $LASTEXITCODE): $args" }
  return $Output
}
Push-Location -LiteralPath $Repository
try {
  $Root = (Invoke-CheckedGit rev-parse --show-toplevel).Trim()
  if (-not $VerifyOnly) {
    $Dirty = @(Invoke-CheckedGit status --porcelain=v1 --untracked-files=all)
    if ($Dirty.Count -ne 0) { throw 'Repository is not clean. Preserve your changes and stop; do not reset or clean.' }
    Invoke-CheckedGit fetch origin main
    $Head = (Invoke-CheckedGit rev-parse HEAD).Trim()
    $Remote = (Invoke-CheckedGit rev-parse origin/main).Trim()
    if ($Head -ne $Base) { throw "Base mismatch: required $Base; HEAD=$Head; origin/main=$Remote. No patch applied." }
    # A newer main does not change the explicitly pinned patch base.
    # Require that base to remain in the fetched upstream history.
    Invoke-CheckedGit merge-base --is-ancestor $Base $Remote
    Invoke-CheckedGit apply --check --binary $Patch
    Invoke-CheckedGit apply --binary $Patch
    Invoke-CheckedGit diff --check
  }
  foreach ($Line in Get-Content -LiteralPath (Join-Path $PackageDirectory 'FILES.txt') -Encoding UTF8) {
    if (-not $Line -or $Line.StartsWith('#')) { continue }
    $Columns = $Line -split "`t"
    if ($Columns.Count -ne 5) { throw 'Invalid FILES.txt row; expected path, type, SHA256, mode, Git blob.' }
    $Relative, $Type, $ExpectedHash, $Mode, $ExpectedBlob = $Columns
    if ([IO.Path]::IsPathRooted($Relative) -or (($Relative -split '[/\\]') -contains '..')) { throw 'Unsafe FILES.txt path.' }
    $Target = Join-Path $Root $Relative
    if ($Type -eq 'D') {
      if (Test-Path -LiteralPath $Target) { throw "Deleted file still exists: $Relative" }
      continue
    }
    $Hash = (Get-FileHash -LiteralPath $Target -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($Hash -eq $ExpectedHash) { continue }
    # Binary never enters a text-normalization fallback. A mismatch is fatal.
    if ($Mode -ne 'git-text') { throw "Binary SHA-256 mismatch: $Relative" }
    $Attribute = (Invoke-CheckedGit check-attr text -- $Relative)
    if ($Attribute -notmatch ': text: (auto|set)$') { throw "Text normalization is not enabled for $Relative" }
    foreach ($Name in @('filter', 'working-tree-encoding')) {
      $Attribute = (Invoke-CheckedGit check-attr $Name -- $Relative)
      if ($Attribute -notmatch ': (unspecified|unset)$') { throw "Unsupported clean transform $Name for $Relative" }
    }
    # Git itself applies .gitattributes text/auto and its binary/EOL rules.
    # Compare the resulting canonical blob, not a blanket CR/LF-stripped hash.
    $Blob = (Invoke-CheckedGit hash-object "--path=$Relative" -- $Target).Trim()
    if ($Blob -ne $ExpectedBlob) { throw "Canonical text content mismatch: $Relative" }
    Write-Host "Verified Git-normalized LF/CRLF text: $Relative"
  }
  if (-not $VerifyOnly) { Invoke-CheckedGit status --short }
  Write-Host 'Verified all payload files. No commit, tag, push or release was created.'
} finally {
  Pop-Location
}
