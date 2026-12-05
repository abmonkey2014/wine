/*
 * wineappbundle.c - Generate macOS .app bundles for Windows executables
 *
 * This tool creates a macOS application bundle wrapper for a Windows .exe
 * so it appears as a native macOS app with the correct icon and name.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <limits.h>
#include <CoreFoundation/CoreFoundation.h>
#include <ApplicationServices/ApplicationServices.h>

static void create_app_bundle(const char *exe_path, const char *app_name, const char *output_dir)
{
    char app_path[PATH_MAX];
    char contents_path[PATH_MAX];
    char macos_path[PATH_MAX];
    char resources_path[PATH_MAX];
    char info_plist_path[PATH_MAX];
    char exe_realpath[PATH_MAX];
    char script_path[PATH_MAX];
    FILE *fp;

    /* Build app bundle structure */
    snprintf(app_path, sizeof(app_path), "%s/%s.app", output_dir, app_name);
    snprintf(contents_path, sizeof(contents_path), "%s/Contents", app_path);
    snprintf(macos_path, sizeof(macos_path), "%s/MacOS", contents_path);
    snprintf(resources_path, sizeof(resources_path), "%s/Resources", contents_path);
    snprintf(info_plist_path, sizeof(info_plist_path), "%s/Info.plist", contents_path);
    snprintf(script_path, sizeof(script_path), "%s/%s", macos_path, app_name);

    /* Create directories */
    mkdir(app_path, 0755);
    mkdir(contents_path, 0755);
    mkdir(macos_path, 0755);
    mkdir(resources_path, 0755);

    /* Get real path of the exe */
    realpath(exe_path, exe_realpath);

    /* Create the launcher script */
    fp = fopen(script_path, "w");
    if (fp) {
        fprintf(fp, "#!/bin/sh\n");
        fprintf(fp, "# Launcher for %s\n", app_name);
        fprintf(fp, "export WINEPREFIX=\"$HOME/.wine-macos\"\n");
        fprintf(fp, "exec wine \"%s\" \"$@\"\n", exe_realpath);
        fclose(fp);
        chmod(script_path, 0755);
    }

    /* Create Info.plist */
    fp = fopen(info_plist_path, "w");
    if (fp) {
        fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        fprintf(fp, "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n");
        fprintf(fp, "<plist version=\"1.0\">\n");
        fprintf(fp, "<dict>\n");
        fprintf(fp, "    <key>CFBundleExecutable</key>\n");
        fprintf(fp, "    <string>%s</string>\n", app_name);
        fprintf(fp, "    <key>CFBundleIdentifier</key>\n");
        fprintf(fp, "    <string>com.wine.%s</string>\n", app_name);
        fprintf(fp, "    <key>CFBundleName</key>\n");
        fprintf(fp, "    <string>%s</string>\n", app_name);
        fprintf(fp, "    <key>CFBundlePackageType</key>\n");
        fprintf(fp, "    <string>APPL</string>\n");
        fprintf(fp, "    <key>CFBundleVersion</key>\n");
        fprintf(fp, "    <string>1.0</string>\n");
        fprintf(fp, "    <key>NSHighResolutionCapable</key>\n");
        fprintf(fp, "    <true/>\n");
        fprintf(fp, "</dict>\n");
        fprintf(fp, "</plist>\n");
        fclose(fp);
    }

    printf("Created app bundle: %s\n", app_path);
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <exe_path> <app_name> [output_dir]\n", argv[0]);
        fprintf(stderr, "  exe_path: Path to the Windows .exe file\n");
        fprintf(stderr, "  app_name: Name for the macOS app bundle\n");
        fprintf(stderr, "  output_dir: Directory to create the app bundle (default: current dir)\n");
        return 1;
    }

    const char *exe_path = argv[1];
    const char *app_name = argv[2];
    const char *output_dir = argc > 3 ? argv[3] : ".";

    create_app_bundle(exe_path, app_name, output_dir);
    return 0;
}