//************************************************************************************************
//
// This file is part of Crystal Class Library (R)
// Copyright (c) 2026 CCL Software Licensing GmbH.
// All Rights Reserved.
//
// Licensed for use under either:
//  1. a Commercial License provided by CCL Software Licensing GmbH, or
//  2. GNU Affero General Public License v3.0 (AGPLv3).
//
// You must choose and comply with one of the above licensing options.
// For more information, please visit ccl.dev.
//
// Filename    : ccl/extras/web/utm.h
// Description : UTM tracking parameter keys for website Urls
//
//************************************************************************************************

#ifndef _ccl_utm_h
#define _ccl_utm_h

#include "ccl/public/base/platform.h"

namespace CCL {
namespace Web {

//////////////////////////////////////////////////////////////////////////////////////////////////
/** UTM (Urchin Tracking Module) parameter keys for website Urls (https://support.google.com/analytics/answer/10917952). */
//////////////////////////////////////////////////////////////////////////////////////////////////

namespace UTM
{
	const CStringPtr kSource = "utm_source";
	const CStringPtr kMedium = "utm_medium";
	const CStringPtr kCampaign = "utm_campaign";
	const CStringPtr kTerm = "utm_term";
	const CStringPtr kContent = "utm_content";
	const CStringPtr kID = "utm_id";
	const CStringPtr kSourcePlatform = "utm_source_platform";
	const CStringPtr kCreativeFormat = "utm_creative_format";
	const CStringPtr kMarketingTactic = "utm_marketing_tactic";
}

} // namespace Web
} // namespace CCL

#endif // _ccl_utm_h
