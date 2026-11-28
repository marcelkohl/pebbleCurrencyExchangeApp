from waflib.Configure import conf


@conf
def supports_bitmap_resource(ctx):
    # waf loads the SDK copy of pebble_sdk_version and ignores the local one,
    # so this check has to live here. SDK 4 no longer sets SDK_VERSION_* on
    # the env, and it still accepts "bitmap" resources.
    platform = 'aplite'
    envs = getattr(ctx, 'all_envs', {})
    target_env = envs[platform] if platform in envs else ctx.env
    major = target_env.SDK_VERSION_MAJOR
    minor = target_env.SDK_VERSION_MINOR
    if isinstance(major, list) or isinstance(minor, list) or major in (None, '') or minor in (None, ''):
        return True
    target_version = int(major) * 0xff + int(minor)
    return target_version >= (0x5 * 0xff + 0x48)


@conf
def appinfo_bitmap_to_png(ctx, appinfo_json):
    if not ctx.supports_bitmap_resource():
        for res in appinfo_json['resources']['media']:
            if res['type'] == 'bitmap':
                res['type'] = 'png'
