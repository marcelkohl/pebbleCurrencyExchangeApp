#pragma once

#include "util/none.h"

#if defined(PBL_PLATFORM_APLITE) || defined(PBL_SDK_2)
#define IF_APLITE_ELSE(aplite, other) aplite
#define APLITE_USAGE
#else
#define IF_APLITE_ELSE(aplite, other) other
#define APLITE_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_BASALT)
#define IF_BASALT_ELSE(basalt, other) basalt
#define BASALT_USAGE
#else
#define IF_BASALT_ELSE(basalt, other) other
#define BASALT_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_CHALK)
#define IF_CHALK_ELSE(chalk, other) chalk
#define CHALK_USAGE
#else
#define IF_CHALK_ELSE(chalk, other) other
#define CHALK_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_DIORITE)
#define IF_DIORITE_ELSE(diorite, other) diorite
#define DIORITE_USAGE
#else
#define IF_DIORITE_ELSE(diorite, other) other
#define DIORITE_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_EMERY)
#define IF_EMERY_ELSE(emery, other) emery
#define EMERY_USAGE
#else
#define IF_EMERY_ELSE(emery, other) other
#define EMERY_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_FLINT)
#define IF_FLINT_ELSE(flint, other) flint
#define FLINT_USAGE
#else
#define IF_FLINT_ELSE(flint, other) other
#define FLINT_USAGE __attribute__((unused))
#endif

#if defined(PBL_PLATFORM_GABBRO)
#define IF_GABBRO_ELSE(gabbro, other) gabbro
#define GABBRO_USAGE
#else
#define IF_GABBRO_ELSE(gabbro, other) other
#define GABBRO_USAGE __attribute__((unused))
#endif