% Line of processes: each knows previous and next PIDs
-module(line).
-export([start/1, send/2, bounce/3, stop/1]).

start(N) when is_integer(N), N > 0 ->
    % spawn N processes with placeholder state, then set neighbors
    Pids = [spawn_link(fun() -> loop(I, undefined, undefined) end) || I <- lists:seq(0, N-1)],
    % set neighbors: for each index i, prev is (i-1) or undefined, next is (i+1) or undefined
    lists:foreach(fun(I) ->
                          Pid = lists:nth(I+1, Pids),
                          Prev = if I == 0 -> undefined; true -> lists:nth(I, Pids) end,
                          Next = if I == N-1 -> undefined; true -> lists:nth(I+2, Pids) end,
                          Pid ! {set_neighbors, Prev, Next}
                  end, lists:seq(0, N-1)),
    % return first pid
    hd(Pids).

send(Pid, Msg) ->
    Pid ! {forward, Msg}, ok.

bounce(Pid, Msg, Times) when is_integer(Times), Times >= 0 ->
    Pid ! {bounce, Msg, Times, forward}, ok.

stop(Pid) ->
    Pid ! stop, ok.

loop(Index, Prev, Next) ->
    receive
        {set_neighbors, P, N} ->
            loop(Index, P, N);

        {forward, Msg} ->
            io:format("~p received message ~p~n", [Index, Msg]),
            case Next of
                undefined -> ok;
                _ -> Next ! {forward, Msg}
            end,
            loop(Index, Prev, Next);

        {bounce, Msg, Times, forward} ->
            io:format("~p received message ~p~n", [Index, Msg]),
            case Next of
                undefined ->
                    % at end: if Times>0 bounce back
                    case {Prev, Times} of
                        {undefined, _} -> ok;
                        {P, T} when T > 0 -> P ! {bounce, Msg, T-1, backward};
                        _ -> ok
                    end;
                _ ->
                    case Times of
                        T when T > 0 -> Next ! {bounce, Msg, T-1, forward};
                        _ -> ok
                    end
            end,
            loop(Index, Prev, Next);

        {bounce, Msg, Times, backward} ->
            io:format("~p received message ~p~n", [Index, Msg]),
            case Prev of
                undefined ->
                    % at beginning: if Times>0 bounce forward
                    case {Next, Times} of
                        {undefined, _} -> ok;
                        {N, T} when T > 0 -> N ! {bounce, Msg, T-1, forward};
                        _ -> ok
                    end;
                _ ->
                    case Times of
                        T when T > 0 -> Prev ! {bounce, Msg, T-1, backward};
                        _ -> ok
                    end
            end,
            loop(Index, Prev, Next);

        stop ->
            % propagate stop to next and exit
            case Next of
                undefined -> ok;
                _ -> Next ! stop
            end,
            exit(normal);

        _Other ->
            loop(Index, Prev, Next)
    end.