; Inno Setup Script for Cherry Studio C++
; CherryStudioCpp.iss

#define MyAppName "Cherry Studio C++"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Cherry Studio"
#define MyAppURL "https://cherry-ai.com"
#define MyAppExeName "CherryStudioCppDemo.exe"

[Setup]
AppName={#MyAppName}
AppVersion={#MyAppVersion}
VersionInfoCompany={#MyAppPublisher}
VersionInfoDescription=Full-featured AI Desktop Application with Automation
VersionInfoTextVersion={#MyAppVersion}
DefaultDirName={autopf}\{#MyAppName}
DisableProgramGroupPage=yes
DefaultGroupName={#MyAppName}
OutputDir=.
OutputBaseFilename=CherryStudioCpp-Setup
Compression=lzma
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
SetupIconFile=resources\icons\cherry_studio_logo.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
AppMutex=CherryStudioCppMutex
AppId={{12345678-1234-1234-1234-123456789012}
AppCopyright=Copyright (C) 2026 {#MyAppPublisher}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "chinesesimplified"; MessagesFile: "compiler:Languages\ChineseSimplified.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; 主程序文件
Source: "build_test\Release\CherryStudioCppDemo.exe"; DestDir: "{app}"; Flags: ignoreversion
; 依赖DLL
Source: "build_test\Release\*.dll"; DestDir: "{app}"; Flags: ignoreversion
; 资源文件
Source: "resources\models.json"; DestDir: "{app}\resources"; Flags: ignoreversion
Source: "resources\i18n.json"; DestDir: "{app}\resources"; Flags: ignoreversion
Source: "resources\icons\*"; DestDir: "{app}\resources\icons"; Flags: ignoreversion recursesubdirs
; 文档
Source: "README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "LICENSE.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\{cm:ProgramOnTheWeb,{#MyAppName}}"; Filename: "{#MyAppURL}"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent

[Registry]
; 注册URL协议处理程序
Root: HKCU; Subkey: "Software\Classes\cherrystudio"; ValueType: string; ValueName: ""; ValueData: "URL:cherrystudio Protocol"; Flags: uninsdeletekey
Root: HKCU; Subkey: "Software\Classes\cherrystudio"; ValueType: string; ValueName: "URL Protocol"; ValueData: ""; Flags: uninsdeletekey
Root: HKCU; Subkey: "Software\Classes\cherrystudio\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\{#MyAppExeName},0"; Flags: uninsdeletekey
Root: HKCU; Subkey: "Software\Classes\cherrystudio\shell\open\command"; ValueType: string; ValueName: ""; ValueData: ""{app}\{#MyAppExeName}"" ""%1"""; Flags: uninsdeletekey
