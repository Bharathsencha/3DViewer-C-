# Install script for directory: /home/bharath/Desktop/3D Viewer C++/lib/opennurbs

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/android_uuid/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/freetype263/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/zlib/cmake_install.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/libopennurbsStatic.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/CMakeFiles/opennurbsStatic.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/opennurbsStatic" TYPE FILE FILES
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_attributes.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_properties.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_settings.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_annotationbase.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_apple_nsfont.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_arc.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_arccurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_archivable_dictionary.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_archive.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_array.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_array_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_base32.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_base64.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_beam.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bezier.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bitmap.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bounding_box.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_box.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_brep.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_circle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_color.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_compress.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_compstat.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_cone.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_convex_poly.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_crc.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curveonsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curveproxy.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_cylinder.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_date.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_decals.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_defines.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_detail.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimension.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimensionformat.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimensionstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dithering.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ellipse.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_embedded_file.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_error.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_evaluate_nurbs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_extensions.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_file_utilities.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_font.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fpoint.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_freetype.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_freetype_include.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fsp.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fsp_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_function_list.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_geometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_gl.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ground_plane.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_group.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hash_table.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hatch.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hsort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_instance.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V2_annotation.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V5_annotation.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V5_dimstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_defines.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_glyph.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_intersect.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ipoint.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_knot.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_layer.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_leader.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_light.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_line.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linear_workflow.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linestyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linetype.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_locale.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_lock.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_lookup.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mapchan.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_material.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_math.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_matrix.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_md5.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_memory.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mesh.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mesh_modifiers.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_model_component.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_model_geometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_nurbscurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_nurbssurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_object.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_object_history.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_objref.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_offsetsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_optimize.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_parse.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_photogrammetry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_plane.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_planesurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pluginlist.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_point.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointcloud.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointgeometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointgrid.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polycurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polyedgecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polyline.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polylinecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_post_effects.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_private_wrap.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_private_wrap_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_progress_reporter.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_qsort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_quacksort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_quaternion.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rand.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_render_channels.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_render_content.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rendering.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_revsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rtree.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_safe_frame.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sectionstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sha1.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_skylight.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sleeplock.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sphere.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_std_string.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_string.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_string_value.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_subd.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_subd_data.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sumsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sun.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_surface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_surfaceproxy.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_symmetry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system_compiler.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system_runtime.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_terminator.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_testclass.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_text.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_text_style.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textcontext.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textdraw.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textglyph.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textiterator.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textlog.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textobject.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textrun.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_texture.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_texture_mapping.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_topology.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_torus.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_unicode.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_userdata.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_uuid.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_version.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_version_number.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_viewport.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_wip.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_workspace.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_xform.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_xml.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_zlib.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/libOpenNURBS.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libOpenNURBS.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/bharath/Desktop/3D Viewer C++/build/lib/opennurbs/CMakeFiles/OpenNURBS.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/OpenNURBS" TYPE FILE FILES
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_attributes.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_properties.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_3dm_settings.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_annotationbase.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_apple_nsfont.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_arc.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_arccurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_archivable_dictionary.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_archive.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_array.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_array_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_base32.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_base64.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_beam.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bezier.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bitmap.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_bounding_box.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_box.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_brep.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_circle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_color.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_compress.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_compstat.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_cone.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_convex_poly.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_crc.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curveonsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_curveproxy.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_cylinder.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_date.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_decals.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_defines.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_detail.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimension.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimensionformat.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dimensionstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_dithering.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ellipse.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_embedded_file.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_error.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_evaluate_nurbs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_extensions.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_file_utilities.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_font.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fpoint.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_freetype.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_freetype_include.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fsp.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_fsp_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_function_list.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_geometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_gl.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ground_plane.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_group.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hash_table.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hatch.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_hsort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_instance.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V2_annotation.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V5_annotation.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_V5_dimstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_defines.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_internal_glyph.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_intersect.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_ipoint.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_knot.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_layer.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_leader.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_light.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_line.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linear_workflow.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linestyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_linetype.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_locale.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_lock.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_lookup.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mapchan.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_material.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_math.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_matrix.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_md5.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_memory.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mesh.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_mesh_modifiers.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_model_component.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_model_geometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_nurbscurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_nurbssurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_object.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_object_history.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_objref.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_offsetsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_optimize.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_parse.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_photogrammetry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_plane.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_planesurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pluginlist.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_point.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointcloud.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointgeometry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_pointgrid.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polycurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polyedgecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polyline.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_polylinecurve.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_post_effects.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_private_wrap.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_private_wrap_defs.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_progress_reporter.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_qsort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_quacksort_template.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_quaternion.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rand.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_render_channels.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_render_content.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rendering.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_revsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_rtree.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_safe_frame.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sectionstyle.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sha1.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_skylight.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sleeplock.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sphere.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_std_string.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_string.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_string_value.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_subd.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_subd_data.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sumsurface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_sun.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_surface.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_surfaceproxy.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_symmetry.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system_compiler.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_system_runtime.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_terminator.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_testclass.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_text.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_text_style.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textcontext.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textdraw.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textglyph.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textiterator.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textlog.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textobject.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_textrun.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_texture.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_texture_mapping.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_topology.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_torus.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_unicode.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_userdata.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_uuid.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_version.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_version_number.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_viewport.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_wip.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_workspace.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_xform.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_xml.h"
    "/home/bharath/Desktop/3D Viewer C++/lib/opennurbs/opennurbs_zlib.h"
    )
endif()

