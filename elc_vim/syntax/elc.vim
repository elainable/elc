" elc syntax highlighting

if exists("b:current_syntax")
    finish
endif

" raw C inside inline { } and #inline { }
syntax include @elcC syntax/c.vim
unlet! b:current_syntax

syntax keyword elcKeyword     func struct union enum typedef trait impl defer static const return do yield if else while for switch case default break continue sizeof
syntax keyword elcType        int char long float double void
syntax keyword elcBool        true false
syntax match   elcDirective   "#\s*\(header\|module\|include\|import\|inline\|define\|macro\|undef\|link\|pkg\|ifdef\|ifndef\|if\|elif\|else\|endif\)\>"
syntax region  elcAttr        start="\[\[" end="\]\]" contains=elcString,elcPath


" Names: Type, Path::func, field after .
syntax match   elcTypeName    "\<[A-Z]\w*\>"
syntax match   elcPath        "\<\w\+\ze::"
syntax match   elcFunc        "\<\w\+\ze\s*("
syntax match   elcOperator    "::\|->\|[-+*/%=!<>&|]"

syntax match   elcComment     "//.*$" contains=@Spell
syntax region  elcString      start=+"+ skip=+\\\\\|\\"+ end=+"+
syntax match   elcChar        "'\(\\.\|[^'\\]\)'"
syntax match   elcNumber      "\<\d\+\(\.\d\+\)\=\>"

syntax region  elcInline      matchgroup=elcKeyword start="\<inline\s*{" end="}" contains=@elcC
syntax region  elcInline      matchgroup=elcDirective start=+#\s*inline\s*\("[^"]*"\s*\)\={+ end=+}+ contains=@elcC

highlight default link elcKeyword    Keyword
highlight default link elcType       Type
highlight default link elcTypeName   Type
highlight default link elcBool       Boolean
highlight default link elcDirective  PreProc
highlight default link elcAttr       PreProc
highlight default link elcComment    Comment
highlight default link elcString     String
highlight default link elcChar       Character
highlight default link elcNumber     Number
highlight default link elcPath       Identifier
highlight default link elcFunc       Function
highlight default link elcOperator   Operator

let b:current_syntax = "elc"
