# Store submission: ordinary unsigned MSIX; Partner Center signs accepted packages.
# Development: explicitly supplied, already trusted signing certificate only.
param([string]$Build='build',[ValidateSet('Submission','Development')][string]$Mode='Submission',[string]$CertificateThumbprint='')
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
Set-Location $root
if ($Mode -eq 'Submission' -and $CertificateThumbprint) { throw 'Submission must not use a developer signing key.' }
if ($Mode -eq 'Development' -and !$CertificateThumbprint) { throw 'Development signing requires an explicit existing certificate thumbprint.' }
$identity=Get-Content store/identity.json -Raw -Encoding UTF8 | ConvertFrom-Json
$cmake=Get-Content CMakeLists.txt -Raw -Encoding UTF8
if ($cmake -notmatch 'project\(DesktopPet VERSION (\d+\.\d+\.\d+)') { throw 'Product version missing.' }
$version=$Matches[1]+'.0'
# MaxVersionTested is this actual tested OS kernel, never an invented Windows 11 result.
$reported=[version](Get-CimInstance Win32_OperatingSystem).Version
$os=[version]::new($reported.Major,$reported.Minor,$reported.Build,[Math]::Max(0,$reported.Revision))
if ($os -lt [version]'10.0.22000.0') { throw 'Packaging requires a tested kernel at least 10.0.22000 (Windows 11 / Server 2025); Server 2022 is compatibility-test only.' }
ctest --test-dir $Build -C Release --output-on-failure
if ($LASTEXITCODE) { throw 'Tests failed.' }
& "$PSScriptRoot/Test-PE.ps1" -Path "$Build/Release/DesktopPet.exe"
python tools/Check-Sensitive.py
if ($LASTEXITCODE) { throw 'Sensitive material detected.' }
$bin=Get-ChildItem "${env:ProgramFiles(x86)}/Windows Kits/10/bin" -Directory | Where-Object { Test-Path "$($_.FullName)/x64/makeappx.exe" } | Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1
if (!$bin) { throw 'Windows SDK MakeAppx not found.' }
# Unique staging; no recursive removal of user directories.
$stage=Join-Path ([IO.Path]::GetTempPath()) ('DesktopPet-MSIX-'+[guid]::NewGuid().ToString('N'))
$unpack=$stage+'-verify'
New-Item $stage -ItemType Directory | Out-Null
New-Item "$stage/data","$stage/Assets","$stage/privacy" -ItemType Directory | Out-Null
$expected=@('DesktopPet.exe','data/dialogue.json','LICENSE','THIRD_PARTY_NOTICES.md','AppxManifest.xml')
Copy-Item "$Build/Release/DesktopPet.exe" "$stage/DesktopPet.exe"
Copy-Item data/dialogue.json "$stage/data/dialogue.json"
Copy-Item LICENSE,THIRD_PARTY_NOTICES.md $stage
foreach ($language in 'zh-TW','en-US','ja-JP') { Copy-Item "docs/privacy/$language.md" "$stage/privacy/$language.md"; $expected+="privacy/$language.md" }
foreach ($asset in Get-ChildItem store/Assets -File -Filter '*.png') { Copy-Item $asset.FullName "$stage/Assets/$($asset.Name)"; $expected+="Assets/$($asset.Name)" }
$manifest=Get-Content store/AppxManifest.xml.in -Raw -Encoding UTF8
foreach ($pair in @(@('NAME',$identity.name),@('PUBLISHER',$identity.publisher),@('VERSION',$version),@('DISPLAY',$identity.displayName),@('PUBLISHER_DISPLAY',$identity.publisherDisplayName),@('MAX_VERSION_TESTED',$os.ToString(4)))) {
 $manifest=$manifest.Replace('@'+$pair[0]+'@',[Security.SecurityElement]::Escape($pair[1]))
}
[IO.File]::WriteAllText("$stage/AppxManifest.xml",$manifest,[Text.UTF8Encoding]::new($false))
python tools/Validate-Store.py $stage
if ($LASTEXITCODE) { throw 'Staged package validation failed.' }
& "$Build/Release/v172_navigation_tests.exe" "$stage/DesktopPet.exe" --resources-only
if ($LASTEXITCODE) { throw 'Staged embedded navigation resources invalid.' }
$stagedFiles=@(Get-ChildItem $stage -File -Recurse | ForEach-Object FullName)
python tools/Check-Sensitive.py @stagedFiles
if ($LASTEXITCODE) { throw 'Sensitive material in staged package.' }
New-Item dist -ItemType Directory -Force | Out-Null
$output=Join-Path $root "dist/DesktopPet-$version-$($Mode.ToLower()).msix"
& "$($bin.FullName)/x64/makeappx.exe" pack /d $stage /p $output /o
if ($LASTEXITCODE) { throw 'MakeAppx validation/pack failed. Staging preserved for inspection.' }
if ($Mode -eq 'Development') {
 & "$($bin.FullName)/x64/signtool.exe" sign /fd SHA256 /sha1 $CertificateThumbprint $output
 if ($LASTEXITCODE) { throw 'Development signing failed.' }
 & "$($bin.FullName)/x64/signtool.exe" verify /pa $output
 if ($LASTEXITCODE) { throw 'Development signature not trusted. No certificate will be installed automatically.' }
}
& "$($bin.FullName)/x64/makeappx.exe" unpack /p $output /d $unpack /o
if ($LASTEXITCODE) { throw 'MakeAppx unpack failed.' }
python tools/Validate-Store.py $unpack --unpacked
if ($LASTEXITCODE) { throw 'Unpacked package validation failed.' }
& "$Build/Release/v172_navigation_tests.exe" "$unpack/DesktopPet.exe" --resources-only
if ($LASTEXITCODE) { throw 'Unpacked embedded navigation resources invalid.' }
foreach ($file in $expected) { if ((Get-FileHash "$stage/$file" -Algorithm SHA256).Hash -cne (Get-FileHash "$unpack/$file" -Algorithm SHA256).Hash) { throw "Package content mismatch: $file" } }
$hash=(Get-FileHash $output -Algorithm SHA256).Hash.ToLower()
[IO.File]::WriteAllText("$output.sha256","$hash  $([IO.Path]::GetFileName($output))`n",[Text.UTF8Encoding]::new($false))
Write-Output "MSIX SHA256: $hash; tested kernel: $os; $output"
Write-Output "Isolated staging retained: $stage and $unpack. Review and remove these exact directories when no longer needed."
