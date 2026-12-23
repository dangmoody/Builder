#define BUILDER_IMPLEMENTATION
#include "../../builder.h"

#define BUILDER_COMPILATION_DATABASE_IMPLEMENTATION
#include "../../builder_compilation_database.h"

#include "../test_compiler_override.h"

int main( int argc, char **argv ) {
	BuilderOptions options = { 0 };
	BuildConfig *config = CreateBuildConfig( &options );

	Test_ApplyCompilerOverride( &options, argc, argv );

	options.selfRebuildConfig = CreateBuildConfig( &options );
	*options.selfRebuildConfig = (BuildConfig) {
		.sourceFiles	= MakeStringList( "build.c" ),
	};

	*config = (BuildConfig) {
		.name					= "config",
		.binaryName				= "test_compilation_database",
		.binaryFolder			= "bin",
		.sourceFiles			= MakeStringList( "src/*.c" ),
		.additionalIncludePaths	= MakeStringList( "include" ),
		.defines				= MakeStringList( "HELPER_VALUE=5" ),
	};

	options.defaultConfig = config;

	if ( HasCommandLineArg( argc, argv, "--compile-commands" ) ) {
		CompilationDatabaseOptions compilationDatabaseOptions = { 0 };

		return Builder_GenerateCompilationDatabase( &options, &compilationDatabaseOptions, argc, argv ) ? 0 : 1;
	}

	return Build( &options, argc, argv );
}
