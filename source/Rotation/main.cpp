/*-----------------------------------------------------------------------*
Project: Recruitment
File: Rotation/main.cpp

Copyright (C) 2018 Nintendo, All rights reserved.

These coded instructions, statements, and computer programs contain proprietary
information of Nintendo and/or its licensed developers and are protected by
national and international copyright laws. They may not be disclosed to third
parties or copied or duplicated in any form, in whole or in part, without the
prior written consent of Nintendo.

The content herein is highly confidential and should be handled accordingly.
*-----------------------------------------------------------------------*/

#include "all.h"
#include <Helpers.h>
#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifndef CANDIDATE
#define CANDIDATE REC2569
#endif

#define CHANNEL_COUNT 1 // [1;4] (or 0 to load unmodified image)


#ifdef HAVE_CHECK
namespace nerd_recruitment
{
    void Check(const TCHAR* path, const Bitmap& original, const Bitmap& rotated, float angleDegree, Timer time);
}
#endif


//static const TCHAR DEFAULT_DATA_FILE[] = { _T(NERD_RECRUITMENT_DIR) _T("/source/Rotation/Data/mountain_512.jpg") };
static const TCHAR DEFAULT_DATA_FILE[] = { _T(NERD_RECRUITMENT_DIR) _T("/source/Rotation/Data/mountain_4096.jpg") };


/*
 * Command line arguments:
 * [file] [angle1] [angle2] ... [angle n]
 */
int _tmain(int argc, TCHAR* argv[])
{
    using namespace CANDIDATE;
    using ::nerd_recruitment::Bitmap;

    // Parse command line
    const TCHAR* path = DEFAULT_DATA_FILE;
    if (argc >= 2)
        path = argv[1];
    std::vector<float> userAngles;
    for (int i = 2; i < argc; ++i)
        userAngles.push_back(float(_ttof(argv[i])));

    // Load image
    Bitmap bmp;
    if (bmp.Load(path, CHANNEL_COUNT) != 0)
    {
        _ftprintf(stderr, _T("Failed to load bitmap file \"%s\"\n"), path);
        return EXIT_FAILURE;
    }
    printf("Using a %ux%u bitmap with %u channel(s) with implementation \"%s\"\n\n", bmp.GetWidth(), bmp.GetHeight(), bmp.GetChannels(), STRINGIFY(CANDIDATE));

    // Split path into directory, name and extension
    const TCHAR* fname = _tcsrchr(path, '/');
#ifdef _WIN32
    if (fname == NULL)
        fname = _tcsrchr(path, '\\');
#endif
    fname = (fname) ? fname + 1 : path;
    unsigned dirLen = unsigned(fname - path);
    const TCHAR* ext = _tcsrchr(fname, '.');
    unsigned fnameLen = static_cast<unsigned>((ext != NULL) ? (ext - fname) : _tcslen(fname));

    // Rotate image
    static const float defaultAngles[] = { 0, 22.5, 45, 67.5, 90, 112.5, 135, 157.5, 180, 202.5, 225, 247.5, 270, 292.5, 315, 337.5 };
    size_t angleCount = sizeof(defaultAngles) / sizeof(defaultAngles[0]);
    const float* angles = defaultAngles;
    if (!userAngles.empty())
    {
        angles = &(userAngles[0]);
        angleCount = userAngles.size();
    }
    try
    {
        GlobalInit();

        for (size_t i = 0; i < angleCount; ++i)
        {
            float angle = angles[i];

            Bitmap rotated;
            rotated.Create(bmp.GetWidth(), bmp.GetHeight(), bmp.GetChannels());

            Timer t1 = GetTimer();
            Rotate(bmp, rotated, angle);
            Timer t2 = GetTimer();
#if HAVE_CHECK
            ::nerd_recruitment::Check(path, bmp, rotated, angle, t2 - t1);
            std::cout << "info: ran solution from namespace " << STRINGIFY(CANDIDATE) << std::endl;
#else
            printf("Rotation by % 6.1f degrees done in %6.1fms\n", angle, TimerToUs(t2 - t1) / 1000.0);
#endif

            TCHAR savePath[256];
            _sntprintf(savePath, sizeof(savePath) / sizeof(TCHAR), _T("%.*s%s-%.*s-rot%+06.1f.png"), dirLen, path, _T(STRINGIFY(CANDIDATE)), fnameLen, fname, angle);
            rotated.SaveAsPng(savePath);
        }

        GlobalTeardown();
    }
    catch (const std::exception& e)
    {
        fprintf(stderr, "An exception was thrown: %s\n", e.what());
        return EXIT_FAILURE;
    }
    catch (...)
    {
        fprintf(stderr, "An exception was thrown\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
