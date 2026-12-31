
#include "profiles/built_in_profiles.h"

QVector<OrganizationProfile> BuiltInProfiles::getAll()
{
    return {
        {
            "general",
            "General Organization",
            "Sort common files into clear categories.",
            {
                {"Documents", {}, {
                    ".pdf", ".doc", ".docx", ".txt", ".rtf", ".odt"
                }},
                {"Spreadsheets", {}, {
                    ".xls", ".xlsx", ".csv"
                }},
                {"Presentations", {}, {
                    ".ppt", ".pptx"
                }},
                {"Images", {}, {
                    ".png", ".jpg", ".jpeg", ".gif", ".bmp",
                    ".svg", ".webp", ".tif", ".tiff"
                }},
                {"Videos", {}, {
                    ".mp4", ".mkv", ".mov", ".avi", ".wmv",
                    ".flv", ".webm", ".m4v"
                }},
                {"Audio", {}, {
                    ".mp3", ".wav", ".aac", ".flac",
                    ".ogg", ".m4a", ".wma"
                }},
                {"Archives", {}, {
                    ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2"
                }},
                {"Installers", {}, {
                    ".exe", ".msi", ".msix"
                }}
            },
            true
        },

        {
            "media",
            "Media Library",
            "Organize images, videos, and audio files.",
            {
                {"Images", {}, {
                    ".png", ".jpg", ".jpeg", ".gif", ".bmp",
                    ".svg", ".webp", ".tif", ".tiff"
                }},
                {"Videos", {}, {
                    ".mp4", ".mkv", ".mov", ".avi", ".wmv",
                    ".flv", ".webm", ".m4v"
                }},
                {"Audio", {}, {
                    ".mp3", ".wav", ".aac", ".flac",
                    ".ogg", ".m4a", ".wma"
                }}
            },
            true
        },

        {
            "development",
            "Developer Workspace",
            "Group source code and common development files.",
            {
                {"C and C++", {}, {
                    ".c", ".cpp", ".h", ".hpp"
                }},
                {"Other Languages", {}, {
                    ".py", ".java", ".cs", ".js", ".ts",
                    ".go", ".rs", ".php", ".rb"
                }},
                {"Web Files", {}, {
                    ".html", ".css", ".json", ".xml"
                }},
                {"Database Files", {}, {
                    ".sql"
                }},
                {"Archives", {}, {
                    ".zip", ".rar", ".7z", ".tar", ".gz"
                }}
            },
            true
        }
    };
}
