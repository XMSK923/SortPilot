#include "core/rules/extension_rules.h"

QStringList ExtensionRules::getAllExtensions()
{
    return {
        // Documents
        ".pdf", ".doc", ".docx", ".txt", ".rtf", ".odt",
        ".xls", ".xlsx", ".csv", ".ppt", ".pptx",

        // Images
        ".png", ".jpg", ".jpeg", ".gif", ".bmp",
        ".svg", ".webp", ".tif", ".tiff",

        // Videos
        ".mp4", ".mkv", ".mov", ".avi", ".wmv",
        ".flv", ".webm", ".m4v",

        // Audio
        ".mp3", ".wav", ".aac", ".flac",
        ".ogg", ".m4a", ".wma",

        // Archives
        ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2",

        // Programming and web development
        ".cpp", ".h", ".hpp", ".c", ".cs", ".java",
        ".py", ".js", ".ts", ".html", ".css",
        ".json", ".xml", ".sql", ".php", ".rb", ".go", ".rs",

        // Applications and installers
        ".exe", ".msi", ".msix"
    };
}

bool ExtensionRules::isKnownExtension(const QString& extension)
{
    QString normalized = extension.trimmed().toLower();

    if (!normalized.startsWith('.'))
    {
        normalized.prepend('.');
    }

    return getAllExtensions().contains(normalized);
}