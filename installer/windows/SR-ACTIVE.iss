; SR-ACTIVE — Windows installer (Inno Setup 6). Build: iscc /DVersion=1.0.0 SR-ACTIVE.iss
; Free product: no license key, no account, no internet connection, no telemetry.
#ifndef Version
  #define Version "1.0.0"
#endif
[Setup]
AppId={{6E5C1B0A-5A43-4C55-9A2F-5352414354AE}
AppName=SR-ACTIVE
AppVersion={#Version}
AppPublisher=SR-AUDIO
DefaultDirName={commoncf64}\VST3
DisableDirPage=yes
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputBaseFilename=SR-ACTIVE_{#Version}_Windows_Setup
Compression=lzma2
SolidCompression=yes
LicenseFile=..\..\docs\EULA.txt
UninstallDisplayName=SR-AUDIO SR-ACTIVE
PrivilegesRequired=admin
WizardStyle=modern

[Files]
Source: "..\..\build\release\SR_ACTIVE_artefacts\Release\VST3\SR-ACTIVE.vst3\*"; DestDir: "{commoncf64}\VST3\SR-AUDIO\SR-ACTIVE.vst3"; Flags: recursesubdirs ignoreversion
Source: "..\..\docs\Manual_JA.md"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE"; Flags: ignoreversion
Source: "..\..\docs\Manual_EN.md"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE"; Flags: ignoreversion
; Licence texts: no "skipifsourcedoesntexist", so ISCC fails if any of them is missing.
Source: "..\..\docs\EULA.txt"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE"; Flags: ignoreversion
Source: "..\..\LICENSE.md"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE"; Flags: ignoreversion
Source: "..\..\THIRD_PARTY_NOTICES.md"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE"; Flags: ignoreversion
; Every licence text in licenses\ (the release workflow runs ci/check_licenses.sh first, which fails if one is missing).
Source: "..\..\licenses\*.txt"; DestDir: "{commonpf64}\SR-AUDIO\SR-ACTIVE\licenses"; Flags: ignoreversion
