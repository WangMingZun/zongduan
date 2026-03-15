; Cherry Studio C++ 完整安装脚本
; CherryStudioCpp-Full-Setup.nsi

; 定义常量
!define APPNAME "Cherry Studio C++"
!define COMPANYNAME "Cherry Studio"
!define DESCRIPTION "Full-featured AI Desktop Application with Automation"
!define VERSIONMAJOR 1
!define VERSIONMINOR 0
!define VERSIONBUILD 0

; 设置默认安装目录
InstallDir $PROGRAMFILES64\CherryStudioCpp

; 设置安装程序输出文件
OutFile "CherryStudioCpp-Setup.exe"

; 设置窗口标题
Name "${APPNAME}"
Caption "${APPNAME} 安装程序 v${VERSIONMAJOR}.${VERSIONMINOR}.${VERSIONBUILD}"

; 设置安装程序的图标
!define MUI_ICON "${NSISDIR}\Contrib\Graphics\Icons\modern-install.ico"
!define MUI_UNICON "${NSISDIR}\Contrib\Graphics\Icons\modern-uninstall.ico"

; 包含MUI2界面
!include "MUI2.nsh"

; 定义页面
!define MUI_WELCOME_PAGE
!define MUI_LICENSE_PAGE
!define MUI_DIRECTORY_PAGE
!define MUI_COMPONENTS_PAGE
!define MUI_FINISH_PAGE

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE.txt"  ; 您需要提供许可证文件
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

; 定义卸载页面
!define MUI_UNPAGE_WELCOME
!define MUI_UNPAGE_CONFIRM
!define MUI_UNPAGE_INSTFILES
!define MUI_UNPAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

; 语言
!insertmacro MUI_LANGUAGE "SimpChinese"

; 安装程序初始化
Section "Cherry Studio C++ (Required)" SecMain
  SectionIn RO
  
  ; 设置输出路径
  SetOutPath "$INSTDIR"
  
  ; 添加主程序文件
  File "..\build_test\Release\CherryStudioCppDemo.exe"
  
  ; 添加依赖的DLL文件
  File "..\build_final\Release\sqlite3.dll"
  File "..\build_final\Release\libcrypto-3-x64.dll"
  File "..\build_final\Release\libssl-3-x64.dll"
  File "..\build_final\Release\tesseract53.dll"
  File "..\build_final\Release\leptonica-1-84-0.dll"
  File "..\build_final\Release\zlib1.dll"
  File "..\build_final\Release\libpng16.dll"
  File "..\build_final\Release\libjpeg-9.dll"
  File "..\build_final\Release\libtiff-5.dll"
  File "..\build_final\Release\libwebp-7.dll"
  File "..\build_final\Release\giflib-7.dll"
  File "..\build_final\Release\openjp2.dll"
  File "..\build_final\Release\bz2.dll"
  File "..\build_final\Release\liblzma.dll"
  File "..\build_final\Release\aws-c-auth.dll"
  File "..\build_final\Release\aws-c-cal.dll"
  File "..\build_final\Release\aws-c-common.dll"
  File "..\build_final\Release\aws-c-compression.dll"
  File "..\build_final\Release\aws-c-event-stream.dll"
  File "..\build_final\Release\aws-c-http.dll"
  File "..\build_final\Release\aws-c-io.dll"
  File "..\build_final\Release\aws-c-mqtt.dll"
  File "..\build_final\Release\aws-c-s3.dll"
  File "..\build_final\Release\aws-c-sdkutils.dll"
  File "..\build_final\Release\aws-checksums.dll"
  File "..\build_final\Release\aws-crt-cpp.dll"
  File "..\build_final\Release\aws-sdk-cpp.dll"
  File "..\build_final\Release\sqlcipher.dll"

  ; 添加资源文件
  SetOutPath "$INSTDIR\resources"
  File "..\resources\models.json"
  File "..\resources\i18n.json"
  
  ; 添加图标
  SetOutPath "$INSTDIR\resources\icons"
  File "..\resources\icons\cherry_studio_logo.ico"
  
  ; 创建开始菜单快捷方式
  CreateDirectory "$SMPROGRAMS\${APPNAME}"
  CreateShortCut "$SMPROGRAMS\${APPNAME}\${APPNAME}.lnk" "$INSTDIR\CherryStudioCpp.exe" "" "$INSTDIR\CherryStudioCpp.exe" 0
  CreateShortCut "$SMPROGRAMS\${APPNAME}\用户手册.lnk" "$INSTDIR\README.md" "" "$INSTDIR\README.md" 0
  CreateShortCut "$SMPROGRAMS\${APPNAME}\卸载程序.lnk" "$INSTDIR\Uninstall.exe" "" "$INSTDIR\Uninstall.exe" 0
  
  ; 创建桌面快捷方式
  CreateShortCut "$DESKTOP\${APPNAME}.lnk" "$INSTDIR\CherryStudioCpp.exe" "" "$INSTDIR\CherryStudioCpp.exe" 0
  
  ; 注册URL协议处理程序
  WriteRegStr HKCU "Software\Classes\cherrystudio" "" "URL:cherrystudio Protocol"
  WriteRegStr HKCU "Software\Classes\cherrystudio" "URL Protocol" ""
  WriteRegStr HKCU "Software\Classes\cherrystudio\DefaultIcon" "" "$INSTDIR\CherryStudioCpp.exe,0"
  WriteRegStr HKCU "Software\Classes\cherrystudio\shell" "" ""
  WriteRegStr HKCU "Software\Classes\cherrystudio\shell\open" "" ""
  WriteRegStr HKCU "Software\Classes\cherrystudio\shell\open\command" "" "$INSTDIR\CherryStudioCpp.exe ""%1"""
  
  ; 写入卸载信息到注册表
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayName" "${APPNAME}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayIcon" "$INSTDIR\CherryStudioCpp.exe,0"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayVersion" "${VERSIONMAJOR}.${VERSIONMINOR}.${VERSIONBUILD}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "Publisher" "${COMPANYNAME}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "HelpLink" "https://docs.cherry-ai.com"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "URLInfoAbout" "https://cherry-ai.com"
  
  ; 创建卸载程序
  WriteUninstaller "$INSTDIR\Uninstall.exe"
SectionEnd

; 创建开始菜单文件夹
SectionGroup /e "开始菜单" SecStartMenu
  Section "开始菜单快捷方式" SecStartMenuMain
    ; 已在主安装部分创建
  SectionEnd
SectionGroupEnd

; 附加组件：开发者工具
Section "开发者工具" SecDevTools
  SetOutPath "$INSTDIR\devtools"
  File "..\devtools\config_templates.json"
  File "..\devtools\api_tester.exe"
SectionEnd

; 附加组件：示例
Section "示例" SecExamples
  SetOutPath "$INSTDIR\examples"
  File "..\examples\basic_automation.json"
  File "..\examples\chat_workflow.json"
  File "..\examples\knowledge_base.json"
SectionEnd

; 安装所需权限
RequestExecutionLevel admin

; 卸载程序
Section "Uninstall"
  ; 删除安装的文件
  Delete "$INSTDIR\CherryStudioCpp.exe"
  Delete "$INSTDIR\sqlite3.dll"
  Delete "$INSTDIR\libcrypto-3-x64.dll"
  Delete "$INSTDIR\libssl-3-x64.dll"
  Delete "$INSTDIR\tesseract53.dll"
  Delete "$INSTDIR\leptonica-1-84-0.dll"
  Delete "$INSTDIR\zlib1.dll"
  Delete "$INSTDIR\libpng16.dll"
  Delete "$INSTDIR\libjpeg-9.dll"
  Delete "$INSTDIR\libtiff-5.dll"
  Delete "$INSTDIR\libwebp-7.dll"
  Delete "$INSTDIR\giflib-7.dll"
  Delete "$INSTDIR\openjp2.dll"
  Delete "$INSTDIR\bz2.dll"
  Delete "$INSTDIR\liblzma.dll"
  Delete "$INSTDIR\aws-c-auth.dll"
  Delete "$INSTDIR\aws-c-cal.dll"
  Delete "$INSTDIR\aws-c-common.dll"
  Delete "$INSTDIR\aws-c-compression.dll"
  Delete "$INSTDIR\aws-c-event-stream.dll"
  Delete "$INSTDIR\aws-c-http.dll"
  Delete "$INSTDIR\aws-c-io.dll"
  Delete "$INSTDIR\aws-c-mqtt.dll"
  Delete "$INSTDIR\aws-c-s3.dll"
  Delete "$INSTDIR\aws-c-sdkutils.dll"
  Delete "$INSTDIR\aws-checksums.dll"
  Delete "$INSTDIR\aws-crt-cpp.dll"
  Delete "$INSTDIR\aws-sdk-cpp.dll"
  Delete "$INSTDIR\sqlcipher.dll"
  Delete "$INSTDIR\Uninstall.exe"
  
  ; 删除资源文件夹
  Delete "$INSTDIR\resources\models.json"
  Delete "$INSTDIR\resources\i18n.json"
  Delete "$INSTDIR\resources\icons\cherry_studio_logo.ico"
  RMDir "$INSTDIR\resources\icons"
  RMDir "$INSTDIR\resources"
  
  ; 删除开发者工具
  Delete "$INSTDIR\devtools\config_templates.json"
  Delete "$INSTDIR\devtools\api_tester.exe"
  RMDir "$INSTDIR\devtools"
  
  ; 删除示例
  Delete "$INSTDIR\examples\basic_automation.json"
  Delete "$INSTDIR\examples\chat_workflow.json"
  Delete "$INSTDIR\examples\knowledge_base.json"
  RMDir "$INSTDIR\examples"
  
  ; 删除文件夹
  RMDir "$INSTDIR"
  
  ; 删除开始菜单快捷方式
  Delete "$SMPROGRAMS\${APPNAME}\*.*"
  RMDir "$SMPROGRAMS\${APPNAME}"
  
  ; 删除桌面快捷方式
  Delete "$DESKTOP\${APPNAME}.lnk"
  
  ; 从注册表删除卸载信息
  DeleteRegKey HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp"
  DeleteRegKey HKCU "Software\Classes\cherrystudio"
SectionEnd

; 安装完成后运行程序
Function .onInstSuccess
  MessageBox MB_YESNO "安装完成！是否立即启动 Cherry Studio C++？" IDYES run_program IDNO no_run
  run_program:
    Exec "$INSTDIR\CherryStudioCpp.exe"
  no_run:
FunctionEnd