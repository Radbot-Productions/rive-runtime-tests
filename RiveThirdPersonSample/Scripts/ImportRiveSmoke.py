import sys
import unreal


source_file = r"F:\git\rive-runtime-radbot\RiveThirdPersonSample\SourceRiveFiles\vehicles.riv"
destination_path = "/Game/RiveSamples"

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

task = unreal.AssetImportTask()
task.filename = source_file
task.destination_path = destination_path
task.automated = True
task.replace_existing = True
task.save = True

asset_tools.import_asset_tasks([task])

imported_paths = list(task.imported_object_paths)
if not imported_paths:
    unreal.log_error("Rive smoke import did not produce an imported asset path")
    sys.exit(1)

for asset_path in imported_paths:
    asset = unreal.load_asset(asset_path)
    if asset is None:
        unreal.log_error(f"Imported asset could not be loaded: {asset_path}")
        sys.exit(1)
    unreal.log(f"RIVE_IMPORT_SMOKE asset={asset_path} class={asset.get_class().get_name()}")

unreal.EditorAssetLibrary.save_directory(destination_path, only_if_is_dirty=False, recursive=True)
