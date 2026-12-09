"""SF3_NO_DEV_DISCS=1 turns the developer's disc list off (28 Nov 2026, SF3PC request 41): disc_paths gives only the
discs the player chose. The default (unset) is unchanged.
    python -I tools/builder/test_no_dev_discs.py"""
import os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
tmp = tempfile.mkdtemp(prefix='nodev_', dir=os.environ.get('TMP'))
os.environ['SF3SYNC_BUILDER_DATA'] = os.path.join(tmp, 'data')
os.environ.pop('SF3_NO_DEV_DISCS', None)
sys.path.insert(0, HERE)
import app_paths

chosen = {'S3': os.path.join(tmp, 'mine.bin')}
settings = {'discs': chosen}
if app_paths.REPO:
    on = app_paths.disc_paths(settings)
    assert on.get('S3') == chosen['S3'] and set(on) >= {'S3'}, on
    assert app_paths.default_discs(), 'default list is empty on a repo/export run'
    for v in ('1', 'true', 'yes'):
        os.environ['SF3_NO_DEV_DISCS'] = v
        assert app_paths.default_discs() == {}
        assert app_paths.disc_paths(settings) == chosen, app_paths.disc_paths(settings)
        assert app_paths.default_patch_folder() == ''        # nor the translation's Patches folder (SF3PC, 28 Nov)
    for v in ('', '0'):
        os.environ['SF3_NO_DEV_DISCS'] = v
        assert app_paths.default_discs()
    # SF3_PATCH_FOLDER (9 Dec 2026): read when asked, before the settings' folder, also with SF3_NO_DEV_DISCS=1
    os.environ['SF3_NO_DEV_DISCS'] = '1'
    assert app_paths.effective_patch_folder({'patch_folder': 'S'}) == 'S'
    os.environ['SF3_PATCH_FOLDER'] = 'V'
    assert app_paths.effective_patch_folder({'patch_folder': 'S'}) == 'V' and app_paths.default_patch_folder() == 'V'
    del os.environ['SF3_PATCH_FOLDER']
    os.environ['SF3_NO_DEV_DISCS'] = ''
else:
    print('no repo here: nothing to switch off')
print('ok')
