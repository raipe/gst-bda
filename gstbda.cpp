/* GStreamer
 * Copyright (C) 2026 Raimo Järvi
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301
 * USA
 */
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "gstbdasrc.h"

static gboolean
plugin_init (GstPlugin * plugin)
{
    if (!gst_bdasrc_plugin_init (plugin))
        return FALSE;

    return TRUE;
}

/* MinGW builds of GStreamer leave GST_PLUGIN_EXPORT empty and rely on the
 * linker exporting every symbol, which also exports thousands of GUIDs from
 * the Windows SDK libraries. Export only the plugin descriptor. */
#if defined(_WIN32) && !defined(_MSC_VER)
#undef GST_PLUGIN_EXPORT
#define GST_PLUGIN_EXPORT __declspec(dllexport)
#endif

GST_PLUGIN_DEFINE (GST_VERSION_MAJOR, GST_VERSION_MINOR,
    bda, "BDA elements",
    plugin_init, VERSION, GST_LICENSE, GST_PACKAGE_NAME,
    GST_PACKAGE_ORIGIN)
