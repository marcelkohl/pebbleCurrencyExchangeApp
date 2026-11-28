import json

from waflib.Configure import conf


@conf
def configure_appinfo(ctx, transforms):
    with open('appinfo.json', 'r') as appinfo_file:
        appinfo_json = json.load(appinfo_file)

    original = json.dumps(appinfo_json)
    for transform in transforms:
        transform(appinfo_json)

    if json.dumps(appinfo_json) == original:
        return

    with open('appinfo.json', 'w') as appinfo_file:
        json.dump(appinfo_json, appinfo_file, indent=2, sort_keys=True, separators=(',', ': '))
