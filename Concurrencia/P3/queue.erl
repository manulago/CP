% Functional queue using {FrontList, BackList}
-module(queue).
-export([empty/0, insert/2, remove/1]).

empty() ->
    {[], []}.

insert({F, B}, Elem) ->
    {F, [Elem | B]}.

remove({[], []}) ->
    empty;
remove({[H | T], B}) ->
    {ok, H, {T, B}};
remove({[], B}) ->
    % flip back list into front and try again (amortized O(1))
    remove({lists:reverse(B), []}).

